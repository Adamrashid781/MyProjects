#!/usr/bin/env python3
"""AS999 - NineNineNine-SP26 Assembler (Python implementation)

Two-pass assembler for the NineNineNine-SP26 CPU.
  Pass 1: Build symbol table (labels and their addresses)
  Pass 2: Generate machine code

Usage: as999.py <source file> <object file> [-l]
  -l : print listing to standard error

Output format: Logisim v2.0 raw hex file (10-bit words, 000-3FF)
"""

from __future__ import annotations

import sys


REGISTERS = {"r0": 0, "r1": 1, "r2": 2, "r3": 3}


def die(msg: str, *, line_no: int | None = None, line_text: str | None = None) -> None:
    if line_no is not None:
        msg = f"Error (line {line_no}): {msg}"
    if line_text is not None:
        msg = f"{msg}\n  {line_text}"
    print(msg, file=sys.stderr)
    sys.exit(1)


def warn(msg: str, *, line_no: int | None = None) -> None:
    if line_no is not None:
        msg = f"Warning (line {line_no}): {msg}"
    print(msg, file=sys.stderr)


def parse_line(line: str):
    """Parse a single assembly line into (label, mnemonic, operands).

    Returns (label_or_None, mnemonic_or_None, [operands]).
    """
    semi = line.find(";")
    if semi >= 0:
        line = line[:semi]
    tokens = line.split()
    if not tokens:
        return None, None, []

    idx = 0
    label = None
    if tokens[idx].endswith(":"):
        label = tokens[idx][:-1].lower()
        idx += 1

    if idx >= len(tokens):
        return label, None, []

    mnemonic = tokens[idx].lower()
    idx += 1
    operands = [t.lower() for t in tokens[idx:]]
    return label, mnemonic, operands


def parse_int(token: str, *, line_no: int, line_text: str) -> int:
    try:
        return int(token, 0)
    except ValueError:
        die(f"invalid number '{token}'", line_no=line_no, line_text=line_text)


def reg(token: str, *, line_no: int, line_text: str) -> int:
    r = REGISTERS.get(token)
    if r is None:
        die(f"invalid register '{token}'", line_no=line_no, line_text=line_text)
    return r


def encode_alu(*, op2: int, rn: int, rm: int, rd: int) -> int:
    # 00 [9:8] | op2 [7:6] | rn [5:4] | rm [3:2] | rd [1:0]
    return (op2 << 6) | (rn << 4) | (rm << 2) | rd


def encode_ldi(*, rd: int, imm7: int) -> int:
    # 1 [9] | imm7 [8:2] | rd [1:0]
    return (1 << 9) | (imm7 << 2) | rd


def encode_branch(*, prefix3: int, target7: int) -> int:
    # prefix3 [9:7] | target7 [6:0]
    return (prefix3 << 7) | target7


def assemble(source_lines: list[str]):
    """Two-pass assembly. Returns (machine_code_words, symbol_table, listing)."""

    parsed: list[tuple[int, str, str | None, str | None, list[str]]] = []
    for i, line in enumerate(source_lines, start=1):
        label, mnemonic, operands = parse_line(line)
        parsed.append((i, line.rstrip("\n"), label, mnemonic, operands))

    # Pass 1: build symbol table
    symbols: dict[str, int] = {}
    address = 0
    for line_no, line_text, label, mnemonic, _operands in parsed:
        if label is not None:
            if label in symbols:
                die(f"label '{label}' defined multiple times", line_no=line_no, line_text=line_text)
            symbols[label] = address
        if mnemonic is not None:
            address += 1
            if address > 128:
                die("program too large (exceeds 128-word instruction memory)", line_no=line_no, line_text=line_text)

    # Pass 2: encode
    code: list[int] = []
    listing: list[tuple[int, int, str]] = []
    address = 0

    for line_no, line_text, _label, mnemonic, operands in parsed:
        if mnemonic is None:
            continue

        ops = list(operands)

        def want(n: int, *, allow_extra: bool = True) -> None:
            if len(ops) < n:
                die(f"{mnemonic} requires {n} operand(s), got {len(ops)}", line_no=line_no, line_text=line_text)
            if allow_extra and len(ops) > n:
                warn(f"extra operands ignored for '{mnemonic}'", line_no=line_no)
                del ops[n:]

        word: int
        asm_text: str
        m = mnemonic

        if m == "ldi":
            want(2)
            rd = reg(ops[0], line_no=line_no, line_text=line_text)
            imm = parse_int(ops[1], line_no=line_no, line_text=line_text)
            if imm < 0 or imm > 127:
                die(f"LDI immediate {imm} out of range (0-127)", line_no=line_no, line_text=line_text)
            word = encode_ldi(rd=rd, imm7=imm)
            asm_text = f"ldi {ops[0]} {imm}"

        elif m in ("bnz", "bcs"):
            want(1)
            target_str = ops[0]
            if target_str in symbols:
                target = symbols[target_str]
            else:
                target = parse_int(target_str, line_no=line_no, line_text=line_text)
            if target < 0 or target > 127:
                die(f"branch target {target} out of range (0-127)", line_no=line_no, line_text=line_text)
            prefix3 = 0b010 if m == "bnz" else 0b011
            word = encode_branch(prefix3=prefix3, target7=target)
            asm_text = f"{m} {target_str}"

        elif m in ("adc", "and", "sub"):
            want(3)
            rd = reg(ops[0], line_no=line_no, line_text=line_text)
            rn = reg(ops[1], line_no=line_no, line_text=line_text)
            rm = reg(ops[2], line_no=line_no, line_text=line_text)
            op2 = {"adc": 0b00, "and": 0b01, "sub": 0b10}[m]
            word = encode_alu(op2=op2, rn=rn, rm=rm, rd=rd)
            asm_text = f"{m} {ops[0]} {ops[1]} {ops[2]}"

        elif m == "not":
            want(2)
            rd = reg(ops[0], line_no=line_no, line_text=line_text)
            rn = reg(ops[1], line_no=line_no, line_text=line_text)
            # ALU op=11 (EXT), Rm selector=00
            word = encode_alu(op2=0b11, rn=rn, rm=0b00, rd=rd)
            asm_text = f"not {ops[0]} {ops[1]}"

        elif m == "in":
            want(2)
            rd = reg(ops[0], line_no=line_no, line_text=line_text)
            port = parse_int(ops[1], line_no=line_no, line_text=line_text)
            if port < 0 or port > 3:
                die(f"IN port {port} out of range (0-3)", line_no=line_no, line_text=line_text)
            # EXT selector=01, port is encoded in Rn
            word = encode_alu(op2=0b11, rn=port, rm=0b01, rd=rd)
            asm_text = f"in {ops[0]} {port}"

        elif m == "out":
            want(2)
            port = parse_int(ops[0], line_no=line_no, line_text=line_text)
            rs = reg(ops[1], line_no=line_no, line_text=line_text)
            if port < 0 or port > 3:
                die(f"OUT port {port} out of range (0-3)", line_no=line_no, line_text=line_text)
            # EXT selector=10.
            # OUT port Rn : data comes from Rn field; port selector is in Rd field.
            word = encode_alu(op2=0b11, rn=rs, rm=0b10, rd=port)
            asm_text = f"out {port} {ops[1]}"

        elif m == "clc":
            want(0)
            # EXT selector=11 (CLC). Rn/Rd are ignored; assembler encodes 0.
            word = encode_alu(op2=0b11, rn=0, rm=0b11, rd=0)
            asm_text = "clc"

        else:
            die(f"unknown instruction '{mnemonic}'", line_no=line_no, line_text=line_text)

        code.append(word)
        listing.append((address, word, asm_text))
        address += 1

    return code, symbols, listing


def main() -> None:
    if len(sys.argv) < 3:
        print("\nUSAGE:  as999.py <source file> <object file> [-l]", file=sys.stderr)
        print("\t-l : print listing to standard error", file=sys.stderr)
        sys.exit(1)

    source_file = sys.argv[1]
    object_file = sys.argv[2]
    do_listing = "-l" in sys.argv[3:]

    try:
        with open(source_file, "r") as f:
            source_lines = f.readlines()
    except FileNotFoundError:
        die(f"cannot open source file '{source_file}'")

    code, symbols, listing = assemble(source_lines)

    with open(object_file, "w") as f:
        f.write("v2.0 raw\n")
        for w in code:
            f.write(f"{w:03X}\n")

    if do_listing:
        print("*** LABEL LIST ***", file=sys.stderr)
        for name in sorted(symbols.keys(), key=lambda k: symbols[k]):
            print(f"{name}\t{symbols[name]:02X}", file=sys.stderr)
        print("*** MACHINE PROGRAM ***", file=sys.stderr)
        for addr, word, asm_text in listing:
            print(f"{addr:02X}:{word:03X}\t{asm_text}", file=sys.stderr)


if __name__ == "__main__":
    main()
