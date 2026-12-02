start:
        LDI  R0 42
        LDI  R1 0
        OUT  0 R0
        OUT  1 R1
halt:
        LDI  R3 1
        AND  R3 R3 R3
        BNZ  halt