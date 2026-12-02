#!/usr/bin/env python3
"""FISCSIM - A FISC Behavioral Simulator (Python implementation)

Simulates execution of FISC machine code from a Logisim v2.0 raw
hex file.

Usage: fiscsim.py <object file> [cycles] [-d]
  cycles : number of cycles to simulate (default: 20)
  -d     : print disassembly listing with each cycle

FISC CPU: 8-bit instructions, 4 registers (R0-R3), 6-bit PC,
single Z flag. Instructions: ADD(00), AND(01), NOT(10), BNZ(11).
"""

import sys

MNEMONICS = {0: "add", 1: "and", 2: "not", 3: "bnz"}


def disassemble(byte):
    """Return assembly string for a machine code byte."""
    op = (byte >> 6) & 0x3
    if op == 3:  # BNZ
        target = byte & 0x3F
        return f"bnz {target}"
    rn = (byte >> 4) & 0x3
    rm = (byte >> 2) & 0x3
    rd = byte & 0x3
    mnem = MNEMONICS[op]
    if op == 2:  # NOT (two operand)
        return f"{mnem} r{rd} r{rn}"
    else:  # ADD, AND (three operand)
        return f"{mnem} r{rd} r{rn} r{rm}"


def simulate(memory, num_cycles, show_disasm):
    """Run the FISC simulator."""
    regs = [0, 0, 0, 0]
    pc = 0
    z = 0

    for cycle in range(1, num_cycles + 1):
        if pc >= len(memory):
            print(f"Error: PC ({pc}) exceeds program size "
                  f"({len(memory)})", file=sys.stderr)
            break

        byte = memory[pc]
        op = (byte >> 6) & 0x3

        if op == 3:  # BNZ
            target = byte & 0x3F
            if z == 0:
                pc = target
            else:
                pc = (pc + 1) & 0x3F
            # BNZ does not modify registers or Z flag
        else:
            rn = (byte >> 4) & 0x3
            rm = (byte >> 2) & 0x3
            rd = byte & 0x3

            if op == 0:  # ADD
                result = (regs[rn] + regs[rm]) & 0xFF
            elif op == 1:  # AND
                result = regs[rn] & regs[rm]
            elif op == 2:  # NOT
                result = (~regs[rn]) & 0xFF

            regs[rd] = result
            z = 1 if result == 0 else 0
            pc = (pc + 1) & 0x3F

        print(f"Cycle:{cycle} State:PC:{pc:02X} Z:{z} "
              f"R0: {regs[0]:02X} R1: {regs[1]:02X} "
              f"R2: {regs[2]:02X} R3: {regs[3]:02X}")
        if show_disasm:
            print(f"Disassembly: {disassemble(byte)}")
            print()


def main():
    if len(sys.argv) < 2:
        print("\nUSAGE:  fiscsim.py <object file> [cycles] [-d]")
        print("\t-d : print disassembly listing with each cycle")
        print("\tif cycles are unspecified the CPU will run for "
              "20 cycles")
        sys.exit(1)

    object_file = sys.argv[1]
    num_cycles = 20
    show_disasm = False

    for arg in sys.argv[2:]:
        if arg == "-d":
            show_disasm = True
        else:
            try:
                num_cycles = int(arg)
            except ValueError:
                print(f"Error: invalid argument '{arg}'",
                      file=sys.stderr)
                sys.exit(1)

    try:
        with open(object_file, "r") as f:
            lines = f.readlines()
    except FileNotFoundError:
        print(f"Error: cannot open object file '{object_file}'",
              file=sys.stderr)
        sys.exit(1)

    if not lines or lines[0].strip() != "v2.0 raw":
        print("Error: invalid hex file - missing 'v2.0 raw' header",
              file=sys.stderr)
        sys.exit(1)

    memory = []
    for i, line in enumerate(lines[1:], start=2):
        line = line.strip()
        if not line:
            continue
        try:
            memory.append(int(line, 16))
        except ValueError:
            print(f"Error: invalid hex value on line {i}: '{line}'",
                  file=sys.stderr)
            sys.exit(1)

    if not memory:
        print("Error: no instructions in hex file", file=sys.stderr)
        sys.exit(1)

    simulate(memory, num_cycles, show_disasm)


if __name__ == "__main__":
    main()
