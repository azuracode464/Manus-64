Manus-64: Concise Documentation

Overview

Educational 64-bit processor with emulator and C99 compiler.

Architecture

· 16 registers (RAX-R15, RIP, RFLAGS)
· Memory: 16MB with protection
· 45 instructions RISC-like
· Mapped I/O: keyboard, timer, serial, IDE
· Interrupts: 16 exceptions + 4 IRQs

Main Instructions

```asm
MOV RAX, 42        # Immediate to register
ADD RAX, RBX       # Addition
JMP 0x1000         # Jump
CALL func          # Function call
RET                # Return
PUSH RAX           # Push to stack
POP RBX            # Pop from stack
OUTB 0x3F8, AL     # Output byte
INB AL, 0x60       # Input byte
INT 0x20           # Software interrupt
```

Memory Layout

· 0x000000: Code/data
· 0x100000: Heap
· 0xB8000: VGA (80x25 text mode)
· 0x0FFE000: Stack
· Remainder: Free

I/O Ports

· 0x60: Keyboard
· 0x40: Timer
· 0x3F8: Serial
· 0x1F0: IDE

C99 Compiler

Usage

```bash
cc program.c -o program.bin
```

Supported Features

· main() functions
· int type
· Arithmetic expressions
· Basic control flow
· Numeric constants

Structure

```
cc/
├── main.c          # Entry point
├── compiler.c      # Coordinator
├── lexer.c         # Lexical analysis
├── parser.c        # Syntactic analysis
└── codegen.c       # Manus-64 code generation
```

Example Code

```c
int main() {
    return 42;
}
```

Emulator

Usage

```bash
m64emu program.bin
m64emu program.bin -s    # Single step
m64emu program.bin -c 1000  # Execute 1000 cycles
```

Modes

· Normal execution: Runs until HLT
· Single step: Instruction by instruction
· Debug: Show registers

Commands (single-step mode)

· Enter: Next instruction
· r: Show registers
· q: Quit

Building

Emulator

```bash
cd emu
make        # Build
make clean  # Clean
make test   # Test
```

Compiler

```bash
cd cc
make        # Build compiler
./cc program.c -o program.bin
```

Complete Example

1. Write C code (test.c):

```c
int main() {
    return 7 + 3;
}
```

1. Compile:

```bash
cd cc
make
./cc test.c -o test.bin
```

1. Run:

```bash
cd emu
make
./m64emu ../cc/test.bin
```

Development API

CPU

```c
Manus64* cpu = cpu_create();
cpu_init(cpu);
cpu_run(cpu, 1000);
cpu_dump_registers(cpu);
```

Memory

```c
MemorySystem* mem = memory_create(16*1024*1024);
memory_write64(mem, 0x1000, 0x1234);
uint64_t val = memory_read64(mem, 0x1000);
```

I/O

```c
IOSystem* io = io_create();
io_outb(io, 0x3F8, 'A');  // Send character
uint8_t data = io_inb(io, 0x60);  // Read keyboard
```

Known Limitations

Emulator

· Basic timer (not precise)
· Simplified IDE (1 sector)
· No MMU/paging

Compiler

· Only int type
· No floating point
· No struct/union
· No standard library

Next Steps

1. Compiler Expansion:
   · More type support
   · Arrays and pointers
   · Function calls
2. Emulator Improvements:
   · More precise timer
   · Additional devices
   · Protected mode
3. Tools:
   · Debugger
   · Assembler
   · Linker

Quick Reference

Registers

· RAX: Return/accumulator
· RBX: Base
· RCX: Counter
· RDX: Data
· RSI/RDI: Index
· RBP: Stack base
· RSP: Stack pointer
· R8-R15: Extra general purpose

Flags

· ZF: Zero (result zero)
· SF: Sign (highest bit)
· CF: Carry (unsigned overflow)
· IF: Interrupts enabled

Common Instructions

· HLT: Stop execution
· NOP: No operation
· CMP A,B: Compare (A-B)
· TEST A,B: AND without storing
· LEA A,B: Calculate effective address

Initial Values

· RIP: 0x1000
· RSP: 0xFFE000
· CS: 0x08
· DS/ES/FS/GS/SS: 0x10

---

Manus-64 - Educational project for learning computer architecture and systems.
