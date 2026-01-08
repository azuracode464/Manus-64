// compiler.h - Cabeçalho PRINCIPAL com todas as definições
#ifndef COMPILER_H
#define COMPILER_H

#include <stdint.h>
#include <stdbool.h>

// ==================== OPCODES DO MANUS-64 ====================
#define OP_NOP          0x00
#define OP_MOV_REG_IMM  0x01
#define OP_MOV_REG_REG  0x02
#define OP_MOV_REG_MEM  0x03
#define OP_MOV_MEM_REG  0x04
#define OP_ADD          0x05
#define OP_SUB          0x06
#define OP_MUL          0x07
#define OP_DIV          0x08
#define OP_AND          0x09
#define OP_OR           0x0A
#define OP_XOR          0x0B
#define OP_NOT          0x0C
#define OP_SHL          0x0D
#define OP_SHR          0x0E
#define OP_CMP          0x0F
#define OP_JMP          0x10
#define OP_JZ           0x11
#define OP_JNZ          0x12
#define OP_JE           0x13
#define OP_JNE          0x14
#define OP_JG           0x15
#define OP_JL           0x16
#define OP_CALL         0x17
#define OP_RET          0x18
#define OP_PUSH         0x19
#define OP_POP          0x1A
#define OP_INC          0x1B
#define OP_DEC          0x1C
#define OP_OUTB         0x1D
#define OP_INB          0x1E
#define OP_INT          0x1F
#define OP_IRET         0x20
#define OP_CLI          0x21
#define OP_STI          0x22
#define OP_LGDT         0x23
#define OP_LIDT         0x24
#define OP_IN           0x25
#define OP_OUT          0x26
#define OP_HLT          0x27
#define OP_LEA          0x28
#define OP_TEST         0x29
#define OP_NEG          0x2A
#define OP_SYSCALL      0x2B
#define OP_SYSRET       0x2C
#define OP_MOVZX        0x2D

// ==================== REGISTRADORES ====================
#define REG_RAX  0
#define REG_RBX  1
#define REG_RCX  2
#define REG_RDX  3
#define REG_RSI  4
#define REG_RDI  5
#define REG_RBP  6
#define REG_RSP  7
#define REG_R8   8
#define REG_R9   9
#define REG_R10  10
#define REG_R11  11
#define REG_R12  12
#define REG_R13  13
#define REG_R14  14
#define REG_R15  15

// ==================== PORTAS DE I/O ====================
#define PORT_SERIAL_DATA   0x3F8
#define PORT_KEYBOARD_DATA 0x60
#define PORT_TIMER         0x40

// ==================== TOKENS (para compatibilidade) ====================
#define TOK_PLUS      1
#define TOK_MINUS     2
#define TOK_STAR      3
#define TOK_SLASH     4
#define TOK_PERCENT   5
#define TOK_EQ        6
#define TOK_NEQ       7
#define TOK_LT        8
#define TOK_GT        9
#define TOK_LE        10
#define TOK_GE        11
#define TOK_BIT_AND   12
#define TOK_BIT_OR    13
#define TOK_BIT_XOR   14
#define TOK_AND       15
#define TOK_OR        16
#define TOK_NOT       17
#define TOK_BIT_NOT   18

// ==================== FUNÇÃO PRINCIPAL ====================
int compile_file(const char* input_file, const char* output_file);
void compiler_error(const char* fmt, ...);

#endif
