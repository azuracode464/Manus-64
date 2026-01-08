Manus-64

https://img.shields.io/badge/License-MIT-blue.svg
https://img.shields.io/badge/Language-C-blue.svg
https://img.shields.io/badge/Architecture-64--bit-green.svg

An educational 64-bit processor emulator with C99 compiler.

Table of Contents

· Overview
· Features
· Quick Start
· Architecture
· Project Structure
· Building
· Usage
· Examples
· Documentation
· Contributing
· License

Overview

Manus-64 is a complete educational system for learning computer architecture, compilers, and operating systems. It includes:

· Emulator: Full-featured 64-bit processor emulation
· C99 Compiler: C compiler targeting the Manus-64 architecture
· Memory System: 16MB with protection
· I/O System: Keyboard, timer, serial, and IDE emulation

Features

Emulator

· 64-bit RISC-like architecture
· 16 general-purpose registers
· 45 implemented instructions
· Memory protection system
· Hardware interrupt support
· Device emulation (keyboard, timer, serial, IDE)

Compiler

· C99 subset compiler
· Generates Manus-64 binary code
· Lexer, parser, and code generator
· Simple but functional compilation pipeline

Quick Start

Prerequisites

· GCC or Clang
· Make
· Standard C libraries

Clone and Build

```bash
# Clone the repository
git clone https://github.com/yourusername/manus-64.git
cd manus-64

# Build both emulator and compiler
make all

# Or build separately
cd emu && make
cd ../cc && make
```

Run a Simple Program

```bash
# Compile a C program
cd cc
./cc examples/hello.c -o hello.bin

# Run it on the emulator
cd ../emu
./m64emu ../cc/hello.bin
```

Architecture

Processor Registers

```
RAX  RBX  RCX  RDX  RSI  RDI  RBP  RSP
R8   R9   R10  R11  R12  R13  R14  R15
RIP  RFLAGS
CS   DS   ES   FS   GS   SS
```

Memory Map

```
0x000000 - 0x0FFFFF:  Code and data (1MB)
0x100000 - 0x1FFFFF:  Heap (1MB)
0xB8000 - 0xBCFFF:    VGA text buffer
0xFFE000 - 0xFFFFFF:  Stack (~8KB)
Remaining:            Free memory
```

Instruction Set

· Data Transfer: MOV, PUSH, POP
· Arithmetic: ADD, SUB, MUL, DIV
· Logic: AND, OR, XOR, NOT
· Control Flow: JMP, CALL, RET, conditional jumps
· I/O: IN, OUT
· System: INT, IRET, HLT, SYSCALL

Project Structure

```
manus-64/
├── emu/                    # Emulator
│   ├── include/           # Header files
│   │   ├── common.h
│   │   ├── cpu.h
│   │   ├── memory.h
│   │   ├── io.h
│   │   └── instructions.h
│   ├── src/               # Source files
│   │   ├── cpu.c
│   │   ├── memory.c
│   │   ├── io.c
│   │   ├── instructions.c
│   │   └── emu.c
│   ├── Makefile
│   └── simple.bin         # Example binary
├── cc/                     # C99 Compiler
│   ├── main.c
│   ├── compiler.c
│   ├── lexer.c
│   ├── parser.c
│   ├── codegen.c
│   ├── compiler.h
│   ├── lexer.h
│   ├── parser.h
│   ├── codegen.h
│   ├── Makefile
│   └── examples/          # Example C programs
├── docs/                   # Documentation
├── tests/                  # Test files
└── Makefile               # Root Makefile
```

Building

Full Build

```bash
make all          # Build everything
make clean        # Clean all build artifacts
```

Emulator Only

```bash
cd emu
make              # Build emulator
make test         # Run tests
make clean        # Clean emulator
```

Compiler Only

```bash
cd cc
make              # Build compiler
make test         # Run tests
make clean        # Clean compiler
```

Usage

Compiler Usage

```bash
./cc source.c -o output.bin    # Compile C to binary
./cc source.c                  # Creates a.bin by default
```

Emulator Usage

```bash
./m64emu program.bin           # Run normally
./m64emu program.bin -s        # Single-step mode
./m64emu program.bin -c 1000   # Run 1000 cycles
./m64emu program.bin -d        # Dump memory after execution
```

Single-Step Mode Commands

· Enter: Execute next instruction
· r: Show registers
· q: Quit

Examples

Example 1: Simple Return

```c
// simple.c
int main() {
    return 42;
}
```

```bash
cd cc
./cc simple.c -o simple.bin
cd ../emu
./m64emu ../cc/simple.bin
```

Example 2: Arithmetic

```c
// calc.c
int main() {
    return (10 + 5) * 2;
}
```

Example 3: Basic I/O (via serial)

```c
// hello.c
int main() {
    // Write "Hello" to serial port
    // This requires inline assembly or compiler extensions
    return 0;
}
```

Documentation

Detailed documentation is available in the docs/ directory:

· DOCS.md: Complete system documentation (English)
· DOCS-PT.md: Complete system documentation (Portuguese)
· API.md: Development API reference
· INSTRUCTIONS.md: Instruction set reference
· COMPILER.md: Compiler usage guide

Contributing

We welcome contributions! Here's how to help:

1. Fork the repository
2. Clone your fork
3. Create a branch for your feature
4. Commit your changes
5. Push to your fork
6. Create a Pull Request

Development Guidelines

· Follow the existing code style
· Add tests for new features
· Update documentation
· Keep the educational focus

Areas Needing Help

· Expand compiler features
· Add more device emulation
· Create assembler
· Add debugging tools
· Write more examples

License

This project is licensed under the MIT License - see the LICENSE file for details.

Acknowledgments

· Inspired by educational projects like xv6, NachOS, and JOS
· Built for computer science education
· Thanks to all contributors and testers

Contact

For questions, suggestions, or contributions:

· Open an Issue
· Submit a Pull Request

---

Manus-64: Learning computer architecture, one instruction at a time.
