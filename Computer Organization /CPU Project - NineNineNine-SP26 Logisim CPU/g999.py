#!/usr/bin/env python3
"""G999 - NineNineNine-SP26 Game Runner

Loads a Logisim ROM image (v2.0 raw) containing NineNineNine-SP26 machine code
and runs the 999 game interactively in a terminal UI.

Usage: g999.py <program.h>

Keys:
  g / G  : PLAY button (input port 0 bit0)
  space  : START/STOP button (port 1 bit0)
  s / S  : cycle speed (full/med/slow)
  q      : quit

I/O conventions (expected by the supplied game program):
  IN  port 0 bit0 = PLAY
  IN  port 1 bit0 = START/STOP
  OUT port 0       = display low byte (value[7:0])
  OUT port 1 bit1:0= display high bits (value[9:8])
  OUT port 2 bit0  = RUN LED
  OUT port 3 bit0  = WIN LED (green)
  OUT port 3 bit1  = LOSE LED (red)

At startup, this program measures how fast the CPU simulation can execute on
the current machine and selects a simulation rate so that the counter reaches
999 in approximately 10 seconds.
"""

from __future__ import annotations

import curses
import sys
import time
from dataclasses import dataclass


def die(msg: str) -> None:
    print(f"Error: {msg}", file=sys.stderr)
    sys.exit(1)


def load_logisim_raw(path: str) -> list[int]:
    try:
        with open(path, "r") as f:
            lines = f.readlines()
    except FileNotFoundError:
        die(f"cannot open program file '{path}'")

    if not lines or lines[0].strip() != "v2.0 raw":
        die("invalid hex file - missing 'v2.0 raw' header")

    words: list[int] = []
    for ln, line in enumerate(lines[1:], start=2):
        s = line.strip()
        if not s:
            continue
        try:
            words.append(int(s, 16) & 0x3FF)
        except ValueError:
            die(f"invalid hex value on line {ln}: '{s}'")

    if not words:
        die("no instructions in program file")

    return words


@dataclass
class CPU:
    mem: list[int]  # length 128, 10-bit words
    regs: list[int]
    pc: int
    z: int
    c: int
    in_ports: list[int]   # 4x8-bit input ports
    out_ports: list[int]  # 4x8-bit output ports

    @staticmethod
    def from_words(words: list[int]) -> "CPU":
        mem = [0] * 128
        for i, w in enumerate(words[:128]):
            mem[i] = w & 0x3FF
        return CPU(mem=mem, regs=[0, 0, 0, 0], pc=0, z=0, c=0,
                   in_ports=[0, 0, 0, 0], out_ports=[0, 0, 0, 0])

    def step(self) -> None:
        word = self.mem[self.pc] & 0x3FF
        next_pc = (self.pc + 1) & 0x7F

        if (word >> 9) & 1:
            # LDI: 1 | imm7 | Rd (Rd is always in bits [1:0])
            rd = word & 0x3
            imm = (word >> 2) & 0x7F
            self.regs[rd] = imm
            self.pc = next_pc
            return

        prefix3 = (word >> 7) & 0x7
        if prefix3 == 0b010:
            # BNZ
            target = word & 0x7F
            self.pc = target if self.z == 0 else next_pc
            return
        if prefix3 == 0b011:
            # BCS
            target = word & 0x7F
            self.pc = target if self.c == 1 else next_pc
            return

        # ALU/EXT class must be 00 in bits [9:8]. If not, treat as NOP.
        if ((word >> 8) & 0x3) != 0:
            self.pc = next_pc
            return

        op2 = (word >> 6) & 0x3
        rn = (word >> 4) & 0x3
        rm = (word >> 2) & 0x3
        rd = word & 0x3

        if op2 == 0b00:
            # ADC Rd Rn Rm
            full = self.regs[rn] + self.regs[rm] + self.c
            result = full & 0xFF
            self.c = 1 if full > 0xFF else 0
            self.regs[rd] = result
            self.z = 1 if result == 0 else 0

        elif op2 == 0b01:
            # AND Rd Rn Rm
            result = self.regs[rn] & self.regs[rm]
            self.regs[rd] = result
            self.z = 1 if result == 0 else 0

        elif op2 == 0b10:
            # SUB Rd Rn Rm, C = no borrow
            a = self.regs[rn]
            b = self.regs[rm]
            result = (a - b) & 0xFF
            self.c = 1 if a >= b else 0
            self.regs[rd] = result
            self.z = 1 if result == 0 else 0

        else:
            # EXT
            if rm == 0b00:
                # NOT Rd Rn
                result = (~self.regs[rn]) & 0xFF
                self.regs[rd] = result
                self.z = 1 if result == 0 else 0

            elif rm == 0b01:
                # IN Rd port (port in Rn)
                port = rn
                self.regs[rd] = self.in_ports[port] & 0xFF

            elif rm == 0b10:
                # OUT port Rn (port in Rd field, source in Rn field)
                port = rd
                self.out_ports[port] = self.regs[rn] & 0xFF

            else:
                # CLC (Rm==11)
                self.c = 0

        self.pc = next_pc


def get_display_value(out0: int, out1: int) -> int:
    return (((out1 & 0x3) << 8) | (out0 & 0xFF)) & 0x3FF


def format_3digits(n: int) -> str:
    return f"{n:03d}"


def estimate_cycles_per_sec(cpu: CPU, *, sample_cycles: int = 200_000) -> float:
    start = time.perf_counter()
    for _ in range(sample_cycles):
        cpu.step()
    end = time.perf_counter()
    dt = end - start
    if dt <= 0:
        return float("inf")
    return sample_cycles / dt


def estimate_cycles_per_increment(words: list[int]) -> int:
    """Estimate the number of CPU cycles per +1 count increment.

    This runs the supplied program, presses START/STOP briefly to enter RUN,
    and measures cycle deltas between display value changes.
    """
    cpu = CPU.from_words(words)

    # Press START/STOP for a short burst to get into RUN.
    cpu.in_ports[1] = 0x01
    for _ in range(16):
        cpu.step()
    cpu.in_ports[1] = 0x00

    # Wait until RUN bit appears on OUT2 bit0, but cap to avoid hanging.
    for _ in range(5000):
        cpu.step()
        if cpu.out_ports[2] & 1:
            break
    else:
        return 1

    last_val = get_display_value(cpu.out_ports[0], cpu.out_ports[1])
    last_cycle = 0
    deltas: list[int] = []

    for cyc in range(1, 200_000):
        cpu.step()
        val = get_display_value(cpu.out_ports[0], cpu.out_ports[1])
        if val != last_val:
            if last_cycle != 0:
                deltas.append(cyc - last_cycle)
                if len(deltas) >= 32:
                    break
            last_cycle = cyc
            last_val = val

    if not deltas:
        return 1
    # Use median-ish (sorted middle) to reduce sensitivity to occasional branches.
    deltas.sort()
    return deltas[len(deltas) // 2]


def run_ui(stdscr, program_path: str, words: list[int]) -> None:
    curses.curs_set(0)
    stdscr.nodelay(True)
    stdscr.keypad(True)

    # Calibrate speed using a separate CPU instance so calibration doesn't change game state.
    calib_cpu = CPU.from_words(words)
    raw_cycles_per_sec = estimate_cycles_per_sec(calib_cpu)
    cycles_per_inc = estimate_cycles_per_increment(words)

    # Target: reach 999 in ~10 seconds => 99.9 increments/sec.
    target_incs_per_sec = 999.0 / 10.0
    target_cycles_per_sec = cycles_per_inc * target_incs_per_sec

    # If the host is too slow, just run as fast as possible.
    speed_factor = 1.0
    if raw_cycles_per_sec != float("inf") and raw_cycles_per_sec > 0:
        speed_factor = min(1.0, raw_cycles_per_sec / target_cycles_per_sec) if target_cycles_per_sec > 0 else 1.0

    effective_cycles_per_sec_base = target_cycles_per_sec
    if speed_factor < 1.0:
        effective_cycles_per_sec_base = raw_cycles_per_sec
    speed_scales = [1.0, 0.1, 0.02]
    speed_scale_idx = 0
    speed_scale = speed_scales[speed_scale_idx]
    effective_cycles_per_sec = effective_cycles_per_sec_base * speed_scale

    cpu = CPU.from_words(words)
    sim_cycles = 0
    last_time = time.perf_counter()
    cycle_budget = 0.0
    last_render = 0.0

    press_new_until = 0.0
    press_ss_until = 0.0
    press_duration = 0.06

    while True:
        now = time.perf_counter()

        # Handle keys
        ch = stdscr.getch()
        while ch != -1:
            if ch in (ord('q'), ord('Q')):
                return
            if ch in (ord('g'), ord('G')):
                press_new_until = max(press_new_until, now + press_duration)
            if ch == ord(' '):
                press_ss_until = max(press_ss_until, now + press_duration)
            if ch in (ord('s'), ord('S')):
                speed_scale_idx = (speed_scale_idx + 1) % len(speed_scales)
                speed_scale = speed_scales[speed_scale_idx]
                effective_cycles_per_sec = effective_cycles_per_sec_base * speed_scale
            ch = stdscr.getch()

        # Apply input buttons as 8-bit ports with bit0.
        cpu.in_ports[0] = 0x01 if now < press_new_until else 0x00
        cpu.in_ports[1] = 0x01 if now < press_ss_until else 0x00

        # Time-driven execution: integrate cycle budget each iteration.
        dt = now - last_time
        if dt < 0:
            dt = 0
        last_time = now
        cycle_budget += dt * effective_cycles_per_sec

        # Bound the catch-up to keep UI responsive.
        max_burst = 50_000
        to_run = int(cycle_budget)
        if to_run > max_burst:
            to_run = max_burst
        for _ in range(to_run):
            cpu.step()
            sim_cycles += 1
        cycle_budget -= to_run

        # Render at ~30 Hz.
        if now - last_render < (1.0 / 30.0):
            time.sleep(0.001)
            continue
        last_render = now

        in0, in1, in2, in3 = cpu.in_ports
        out0, out1, out2, out3 = cpu.out_ports
        val10 = get_display_value(out0, out1)
        shown = val10 % 1000

        run = out2 & 1
        win_led = out3 & 1
        lose_led = (out3 >> 1) & 1

        stdscr.erase()
        stdscr.addstr(0, 0, "NineNineNine-SP26 999 Game (g=PLAY, space=START/STOP, q=quit)")
        stdscr.addstr(1, 0, f"Program: {program_path}")

        stdscr.addstr(3, 0, f"Display: {format_3digits(shown)}   Raw10: {val10:4d} (0x{val10:03X})")
        stdscr.addstr(4, 0, f"LEDs:    RUN:{run}  WIN:{win_led}  LOSE:{lose_led}")

        stdscr.addstr(6, 0, f"CPU: PC:{cpu.pc:02X}  Z:{cpu.z}  C:{cpu.c}  IR:{cpu.mem[cpu.pc]:03X}")
        stdscr.addstr(7, 0, f"REG: R0:{cpu.regs[0]:02X}  R1:{cpu.regs[1]:02X}  R2:{cpu.regs[2]:02X}  R3:{cpu.regs[3]:02X}")
        stdscr.addstr(8, 0, f"  IN: IN0:{in0:02X}  IN1:{in1:02X}  IN2:{in2:02X}  IN3:{in3:02X}")
        stdscr.addstr(9, 0, f" OUT: OUT0:{out0:02X} OUT1:{out1:02X} OUT2:{out2:02X} OUT3:{out3:02X}")

        stdscr.addstr(11, 0, f"Calib: cycles/inc ~ {cycles_per_inc}")
        stdscr.addstr(12, 0, f"Speed: target cycles/s ~ {target_cycles_per_sec:,.0f}")
        stdscr.addstr(13, 0, f"Speed: host cycles/s   ~ {raw_cycles_per_sec:,.0f}")
        stdscr.addstr(14, 0, f"Speed: scale           x{speed_scale:g}")
        if speed_factor < 1.0:
            stdscr.addstr(15, 0, "Speed: host too slow; running as fast as possible")
        else:
            stdscr.addstr(15, 0, "Speed: running near target")

        stdscr.refresh()


def main() -> None:
    if len(sys.argv) != 2:
        print("\nUSAGE:  g999.py <program.h>", file=sys.stderr)
        sys.exit(1)

    program_path = sys.argv[1]
    words = load_logisim_raw(program_path)
    curses.wrapper(run_ui, program_path, words)


if __name__ == "__main__":
    main()
