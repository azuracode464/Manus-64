#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stdbool.h>

// Definições básicas
#define MEMORY_SIZE (16 * 1024 * 1024)  // 16MB
#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000
#define IDT_SIZE 256
#define GDT_SIZE 8

// Portas de I/O
#define PORT_PIC_MASTER_CMD  0x20
#define PORT_PIC_MASTER_DATA 0x21
#define PORT_PIC_SLAVE_CMD   0xA0
#define PORT_PIC_SLAVE_DATA  0xA1
#define PORT_KEYBOARD_DATA   0x60
#define PORT_KEYBOARD_STATUS 0x64
#define PORT_IDE_DATA        0x1F0
#define PORT_IDE_ERROR       0x1F1
#define PORT_IDE_SECTOR      0x1F2
#define PORT_IDE_COMMAND     0x1F7
#define PORT_SERIAL_DATA     0x3F8
#define PORT_TIMER           0x40

// IRQs
#define IRQ_TIMER 17
#define IRQ_KEYBOARD 18
#define IRQ_MOUSE 19
#define IRQ_SERIAL 20

// Exceções
typedef enum {
    EXC_DIV_ZERO = 0,
    EXC_DEBUG = 1,
    EXC_NMI = 2,
    EXC_BREAKPOINT = 3,
    EXC_OVERFLOW = 4,
    EXC_BOUND = 5,
    EXC_INVALID_OP = 6,
    EXC_NO_DEVICE = 7,
    EXC_DOUBLE_FAULT = 8,
    EXC_COPROC_SEG = 9,
    EXC_INVALID_TSS = 10,
    EXC_SEG_NOT_PRESENT = 11,
    EXC_STACK_FAULT = 12,
    EXC_GENERAL_PROTECTION = 13,
    EXC_PAGE_FAULT = 14,
    EXC_RESERVED = 15
} Exception;

// Instruções (45 total)
typedef enum {
    OP_NOP = 0x00,
    OP_MOV_REG_IMM = 0x01,
    OP_MOV_REG_REG = 0x02,
    OP_MOV_REG_MEM = 0x03,
    OP_MOV_MEM_REG = 0x04,
    OP_ADD = 0x05,
    OP_SUB = 0x06,
    OP_MUL = 0x07,
    OP_DIV = 0x08,
    OP_AND = 0x09,
    OP_OR = 0x0A,
    OP_XOR = 0x0B,
    OP_NOT = 0x0C,
    OP_SHL = 0x0D,
    OP_SHR = 0x0E,
    OP_CMP = 0x0F,
    OP_JMP = 0x10,
    OP_JZ = 0x11,
    OP_JNZ = 0x12,
    OP_JE = 0x13,
    OP_JNE = 0x14,
    OP_JG = 0x15,
    OP_JL = 0x16,
    OP_CALL = 0x17,
    OP_RET = 0x18,
    OP_PUSH = 0x19,
    OP_POP = 0x1A,
    OP_INC = 0x1B,
    OP_DEC = 0x1C,
    OP_OUTB = 0x1D,
    OP_INB = 0x1E,
    OP_INT = 0x1F,
    OP_IRET = 0x20,
    OP_CLI = 0x21,
    OP_STI = 0x22,
    OP_LGDT = 0x23,
    OP_LIDT = 0x24,
    OP_IN = 0x25,
    OP_OUT = 0x26,
    OP_HLT = 0x27,
    OP_LEA = 0x28,
    OP_TEST = 0x29,
    OP_NEG = 0x2A,
    OP_SYSCALL = 0x2B,
    OP_SYSRET = 0x2C,
    OP_MOVZX = 0x2D
} Opcode;

// Flags
#define FLAG_CF (1 << 0)  // Carry
#define FLAG_ZF (1 << 6)  // Zero
#define FLAG_SF (1 << 7)  // Sign
#define FLAG_IF (1 << 9)  // Interrupt Enable

// Registradores
typedef enum {
    REG_RAX = 0,
    REG_RBX = 1,
    REG_RCX = 2,
    REG_RDX = 3,
    REG_RSI = 4,
    REG_RDI = 5,
    REG_RBP = 6,
    REG_RSP = 7,
    REG_R8  = 8,
    REG_R9  = 9,
    REG_R10 = 10,
    REG_R11 = 11,
    REG_R12 = 12,
    REG_R13 = 13,
    REG_R14 = 14,
    REG_R15 = 15
} Register;

// Estruturas para GDT e IDT
typedef struct {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_mid;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
} __attribute__((packed)) GDTEntry;

typedef struct {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t type_attr;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t zero;
} __attribute__((packed)) IDTEntry;

#endif // COMMON_H
