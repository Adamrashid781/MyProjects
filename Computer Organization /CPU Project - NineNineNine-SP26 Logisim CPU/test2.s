start:
        LDI  R0 0x18
        NOT  R0 R0
        LDI  R1 0x03
        OUT  0 R0
        OUT  1 R1
halt:
        LDI  R3 1
        AND  R3 R3 R3
        BNZ  halt