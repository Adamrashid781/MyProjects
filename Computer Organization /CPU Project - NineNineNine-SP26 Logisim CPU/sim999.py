#!/usr/bin/env python3
"""SIM999 - NineNineNine-SP26 Behavioral Simulator (Python implementation)

Simulates execution of NineNineNine-SP26 machine code from a Logisim v2.0 raw
hex file (10-bit words).

Usage: sim999.py <object file> [cycles] [-d] [-i events.txt]
  cycles        : number of cycles to simulate (default: 20)
  -d            : print disassembly with each cycle
  -i events.txt : inject I/O input events by cycle (optional)

CPU model:
  - 128-word instruction memory (PC is 7 bits, wraps modulo 128)
  - 4 registers (R0-R3, 8-bit)
  - flags: Z, C
  - I/O ports: 4 input ports (IN0-IN3) and 4 output ports (OUT0-OUT3), 8-bit each

Event file format (events.txt):
  Each non-empty line: <cycle> <port> <value> [; comment]
    - cycle: 1-based cycle number
    - port: 0..3
    - value: integer (0x.., 0b.., or decimal), stored as 8-bit
  Events are applied at the start of the given cycle before instruction fetch.
  Events drive the input ports only.
  If no events file is provided, IN0-IN3 remain 0.
"""

from __future__ import annotations

import sys


def die(msg: str) -> None:
    print(f"Error: {msg}", file=sys.stderr)
    sys.exit(1)


def parse_int(token: str, *, ctx: str) -> int:
    try:
        return int(token, 0)
    except ValueError:
        die(f"invalid number '{token}' in {ctx}")


def disassemble(word: int) -> str:
    word &= 0x3FF
    if (word >> 9) & 1:
        rd = word & 0x3
        imm = (word >> 2) & 0x7F
        return f"ldi r{rd} {imm}"

    prefix3 = (word >> 7) & 0x7
    if prefix3 == 0b010:
        return f"bnz {word & 0x7F}"
    if prefix3 == 0b011:
        return f"bcs {word & 0x7F}"

    if ((word >> 8) & 0x3) != 0:
        return f".word 0x{word:03X}"  # reserved/unknown class

    op2 = (word >> 6) & 0x3
    rn = (word >> 4) & 0x3
    rm = (word >> 2) & 0x3
    rd = word & 0x3

    if op2 == 0b00:
        return f"adc r{rd} r{rn} r{rm}"
    if op2 == 0b01:
        return f"and r{rd} r{rn} r{rm}"
    if op2 == 0b10:
        return f"sub r{rd} r{rn} r{rm}"

    # EXT
    if rm == 0b00:
        return f"not r{rd} r{rn}"
    if rm == 0b01:
        return f"in r{rd} {rn}"
    if rm == 0b10:
        return f"out {rd} r{rn}"

    # EXT selector=11
    return "clc"


def load_events(path: str) -> dict[int, list[tuple[int, int]]]:
    """Return mapping cycle -> list of (port, value)."""
    events: dict[int, list[tuple[int, int]]] = {}
    try:
        with open(path, "r") as f:
            lines = f.readlines()
    except FileNotFoundError:
        die(f"cannot open events file '{path}'")

    for i, raw in enumerate(lines, start=1):
        line = raw
        semi = line.find(";")
        if semi >= 0:
            line = line[:semi]
        line = line.strip()
        if not line:
            continue
        parts = line.split()
        if len(parts) < 3:
            die(f"events file '{path}' line {i}: expected '<cycle> <port> <value>'")
        cyc = parse_int(parts[0], ctx=f"events file '{path}' line {i}")
        port = parse_int(parts[1], ctx=f"events file '{path}' line {i}")
        val = parse_int(parts[2], ctx=f"events file '{path}' line {i}")
        if cyc <= 0:
            die(f"events file '{path}' line {i}: cycle must be >= 1")
        if port < 0 or port > 3:
            die(f"events file '{path}' line {i}: port must be 0..3")
        val &= 0xFF
        events.setdefault(cyc, []).append((port, val))

    return events


def simulate(memory_words: list[int], num_cycles: int, show_disasm: bool, events_file: str | None) -> None:
    regs = [0, 0, 0, 0]
    pc = 0
    z = 0
    c = 0
    in_ports = [0, 0, 0, 0]
    out_ports = [0, 0, 0, 0]
    events = load_events(events_file) if events_file else {}

    # Instruction memory is exactly 128 words; missing words are 0.
    mem = [0] * 128
    for i, w in enumerate(memory_words[:128]):
        mem[i] = w & 0x3FF

    for cycle in range(1, num_cycles + 1):
        # Apply I/O events for this cycle before fetch
        for port, val in events.get(cycle, []):
            in_ports[port] = val

        word = mem[pc]
        old_pc = pc

        # Defaults
        next_pc = (pc + 1) & 0x7F
        wrote_reg = None  # index or None

        if (word >> 9) & 1:
            rd = word & 0x3
            imm = (word >> 2) & 0x7F
            regs[rd] = imm
            wrote_reg = rd
            pc = next_pc

        else:
            prefix3 = (word >> 7) & 0x7
            if prefix3 == 0b010:  # BNZ
                target = word & 0x7F
                pc = target if z == 0 else next_pc
            elif prefix3 == 0b011:  # BCS
                target = word & 0x7F
                pc = target if c == 1 else next_pc
            else:
                # ALU / EXT
                if ((word >> 8) & 0x3) != 0:
                    # Undefined class, treat as NOP
                    pc = next_pc
                else:
                    op2 = (word >> 6) & 0x3
                    rn = (word >> 4) & 0x3
                    rm = (word >> 2) & 0x3
                    rd = word & 0x3

                    if op2 == 0b00:  # ADC
                        full = regs[rn] + regs[rm] + c
                        result = full & 0xFF
                        c = 1 if full > 0xFF else 0
                        regs[rd] = result
                        z = 1 if result == 0 else 0
                        wrote_reg = rd

                    elif op2 == 0b01:  # AND
                        result = regs[rn] & regs[rm]
                        regs[rd] = result
                        z = 1 if result == 0 else 0
                        wrote_reg = rd

                    elif op2 == 0b10:  # SUB (C = no borrow)
                        a = regs[rn]
                        b = regs[rm]
                        result = (a - b) & 0xFF
                        c = 1 if a >= b else 0
                        regs[rd] = result
                        z = 1 if result == 0 else 0
                        wrote_reg = rd

                    else:
                        # EXT
                        if rm == 0b00:  # NOT
                            result = (~regs[rn]) & 0xFF
                            regs[rd] = result
                            z = 1 if result == 0 else 0
                            wrote_reg = rd

                        elif rm == 0b01:  # IN (rn is port)
                            port = rn
                            regs[rd] = in_ports[port] & 0xFF
                            wrote_reg = rd

                        elif rm == 0b10:  # OUT (rd is port, rn is source)
                            port = rd
                            out_ports[port] = regs[rn] & 0xFF

                        else:
                            # CLC (Rm==11)
                            c = 0

                    # All ALU/EXT instructions advance PC by default.
                    pc = next_pc

        # Print state after execution
        print(
            f"Cycle:{cycle} "
            f"State:PC:{pc:02X} IR:{word:03X} Z:{z} C:{c} "
            f"R0:{regs[0]:02X} R1:{regs[1]:02X} R2:{regs[2]:02X} R3:{regs[3]:02X}"
        )
        print(
            f" IN: IN0:{in_ports[0]:02X} IN1:{in_ports[1]:02X} IN2:{in_ports[2]:02X} IN3:{in_ports[3]:02X}"
        )
        print(
            f"OUT: OUT0:{out_ports[0]:02X} OUT1:{out_ports[1]:02X} OUT2:{out_ports[2]:02X} OUT3:{out_ports[3]:02X}"
        )
        if show_disasm:
            print(f"Disassembly: {disassemble(word)}")
            if events.get(cycle):
                evs = ", ".join([f"in{p}={v:02X}" for p, v in events[cycle]])
                print(f"Events: {evs}")
            print()


def main() -> None:
    if len(sys.argv) < 2:
        print("\nUSAGE:  sim999.py <object file> [cycles] [-d] [-i events.txt]", file=sys.stderr)
        print("\t-d : print disassembly listing with each cycle", file=sys.stderr)
        print("\t-i : inject I/O events", file=sys.stderr)
        print("\tif cycles are unspecified the CPU will run for 20 cycles", file=sys.stderr)
        sys.exit(1)

    object_file = sys.argv[1]
    num_cycles = 20
    show_disasm = False
    events_file = None

    args = sys.argv[2:]
    i = 0
    while i < len(args):
        a = args[i]
        if a == "-d":
            show_disasm = True
            i += 1
        elif a == "-i":
            if i + 1 >= len(args):
                die("-i requires an events file path")
            events_file = args[i + 1]
            i += 2
        else:
            try:
                num_cycles = int(a)
            except ValueError:
                die(f"invalid argument '{a}'")
            i += 1

    try:
        with open(object_file, "r") as f:
            lines = f.readlines()
    except FileNotFoundError:
        die(f"cannot open object file '{object_file}'")

    if not lines or lines[0].strip() != "v2.0 raw":
        die("invalid hex file - missing 'v2.0 raw' header")

    memory: list[int] = []
    for ln, line in enumerate(lines[1:], start=2):
        s = line.strip()
        if not s:
            continue
        try:
            memory.append(int(s, 16) & 0x3FF)
        except ValueError:
            die(f"invalid hex value on line {ln}: '{s}'")

    if not memory:
        die("no instructions in hex file")

    simulate(memory, num_cycles, show_disasm, events_file)


if __name__ == "__main__":
    main()
