#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include "cpu.h"
#include "memory.h"
#include "io.h"

typedef struct {
    Manus64* cpu;
    MemorySystem* memory;
    IOSystem* io;
    bool stop_execution;
} ExecutionContext;

// Decodificação de instruções
typedef struct {
    Opcode opcode;
    uint8_t reg1;
    uint8_t reg2;
    uint64_t imm;
    uint64_t mem_addr;
    uint16_t port;
    bool has_imm;
    bool has_mem;
    bool has_port;
} Instruction;

// Funções públicas
Instruction decode_instruction(Manus64* cpu, MemorySystem* mem);
bool execute_instruction(ExecutionContext* ctx, Instruction* instr);

// Implementações por categoria
bool execute_data_transfer(ExecutionContext* ctx, Instruction* instr);
bool execute_arithmetic(ExecutionContext* ctx, Instruction* instr);
bool execute_logical(ExecutionContext* ctx, Instruction* instr);
bool execute_control_flow(ExecutionContext* ctx, Instruction* instr);
bool execute_stack_ops(ExecutionContext* ctx, Instruction* instr);
bool execute_io_ops(ExecutionContext* ctx, Instruction* instr);
bool execute_system_ops(ExecutionContext* ctx, Instruction* instr);

// Utilitários
uint64_t get_operand_value(Manus64* cpu, uint8_t reg);
void set_operand_value(Manus64* cpu, uint8_t reg, uint64_t value);
uint64_t calculate_effective_address(Manus64* cpu, Instruction* instr);
void update_flags_arithmetic(Manus64* cpu, uint64_t result, 
                            uint64_t a, uint64_t b, bool is_subtraction);
void update_flags_logical(Manus64* cpu, uint64_t result);

// Macros para acesso a registradores
#define GET_REG(cpu, reg) (*((uint64_t*)&(cpu)->regs + (reg)))
#define SET_REG(cpu, reg, value) (GET_REG(cpu, reg) = (value))

#endif // INSTRUCTIONS_H
