#!/usr/bin/env python3
"""FISCAS - A FISC Assembler (Python implementation)

Two-pass assembler for the FISC CPU.
  Pass 1: Build symbol table (labels and their addresses)
  Pass 2: Generate machine code

Usage: fiscas.py <source file> <object file> [-l]
  -l : print listing to standard error

Output format: Logisim v2.0 raw hex file
"""

import sys

OPCODES = {"add": 0, "and": 1, "not": 2, "bnz": 3}
REGISTERS = {"r0": 0, "r1": 1, "r2": 2, "r3": 3}


def parse_line(line):
    """Parse a single assembly line into (label, mnemonic, operands).

    Returns (label_or_None, mnemonic_or_None, [operands]).
    """
    # Strip comments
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


def assemble(source_lines):
    """Two-pass assembly. Returns (machine_code, symbol_table, listing)."""
    parsed = []  # list of (label, mnemonic, operands, original_line)
    for line in source_lines:
        label, mnemonic, operands = parse_line(line)
        parsed.append((label, mnemonic, operands, line.rstrip()))

    # Pass 1: build symbol table
    symbols = {}
    address = 0
    for label, mnemonic, operands, _ in parsed:
        if label is not None:
            if label in symbols and symbols[label] is not None:
                print(f"Error: label '{label}' defined at multiple "
                      f"addresses", file=sys.stderr)
                sys.exit(1)
            symbols[label] = address
        if mnemonic is not None:
            if mnemonic not in OPCODES:
                print(f"Error: unknown instruction '{mnemonic}'",
                      file=sys.stderr)
                sys.exit(1)
            address += 1

    # Pass 2: generate machine code
    code = []
    listing = []
    address = 0
    for label, mnemonic, operands, orig in parsed:
        if mnemonic is None:
            continue

        op = OPCODES[mnemonic]

        if mnemonic in ("add", "and"):
            if len(operands) != 3:
                print(f"Error: {mnemonic} requires 3 operands, "
                      f"got {len(operands)}", file=sys.stderr)
                sys.exit(1)
            rd = REGISTERS.get(operands[0])
            rn = REGISTERS.get(operands[1])
            rm = REGISTERS.get(operands[2])
            if rd is None or rn is None or rm is None:
                print(f"Error: invalid register in '{mnemonic} "
                      f"{' '.join(operands)}'", file=sys.stderr)
                sys.exit(1)
            byte = (op << 6) | (rn << 4) | (rm << 2) | rd

        elif mnemonic == "not":
            if len(operands) != 2:
                print(f"Error: not requires 2 operands, "
                      f"got {len(operands)}", file=sys.stderr)
                sys.exit(1)
            rd = REGISTERS.get(operands[0])
            rn = REGISTERS.get(operands[1])
            if rd is None or rn is None:
                print(f"Error: invalid register in 'not "
                      f"{' '.join(operands)}'", file=sys.stderr)
                sys.exit(1)
            byte = (op << 6) | (rn << 4) | (0 << 2) | rd

        elif mnemonic == "bnz":
            if len(operands) != 1:
                print(f"Error: bnz requires 1 operand, "
                      f"got {len(operands)}", file=sys.stderr)
                sys.exit(1)
            target_str = operands[0]
            if target_str in symbols:
                target = symbols[target_str]
            else:
                try:
                    target = int(target_str)
                except ValueError:
                    print(f"Error: undefined label '{target_str}'",
                          file=sys.stderr)
                    sys.exit(1)
            if target < 0 or target > 63:
                print(f"Error: branch target {target} out of range "
                      f"(0-63)", file=sys.stderr)
                sys.exit(1)
            byte = (op << 6) | target

        code.append(byte)
        # Build listing: reconstruct clean assembly text
        if mnemonic in ("add", "and"):
            asm_text = (f"{mnemonic} {operands[0]} {operands[1]} "
                        f"{operands[2]}")
        elif mnemonic == "not":
            asm_text = f"{mnemonic} {operands[0]} {operands[1]}"
        elif mnemonic == "bnz":
            asm_text = f"{mnemonic} {operands[0]}"
        listing.append((address, byte, asm_text))
        address += 1

    return code, symbols, listing


def main():
    if len(sys.argv) < 3:
        print("\nUSAGE:  fiscas.py <source file> <object file> [-l]")
        print("\t\t-l : print listing to standard error")
        sys.exit(1)

    source_file = sys.argv[1]
    object_file = sys.argv[2]
    do_listing = "-l" in sys.argv[3:]

    try:
        with open(source_file, "r") as f:
            source_lines = f.readlines()
    except FileNotFoundError:
        print(f"Error: cannot open source file '{source_file}'",
              file=sys.stderr)
        sys.exit(1)

    code, symbols, listing = assemble(source_lines)

    # Write object file in Logisim v2.0 raw format
    with open(object_file, "w") as f:
        f.write("v2.0 raw\n")
        for byte in code:
            f.write(f"{byte:02X}\n")

    # Print listing to stderr if requested
    if do_listing:
        print("*** LABEL LIST ***", file=sys.stderr)
        for name in sorted(symbols.keys(),
                           key=lambda k: symbols[k]):
            print(f"{name}\t{symbols[name]:02X}", file=sys.stderr)
        print("*** MACHINE PROGRAM ***", file=sys.stderr)
        for addr, byte, asm_text in listing:
            print(f"{addr:02X}:{byte:02X}\t{asm_text}",
                  file=sys.stderr)


if __name__ == "__main__":
    main()
