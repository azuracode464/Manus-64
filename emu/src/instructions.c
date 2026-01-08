#include "instructions.h"
#include <stdio.h>
#include <string.h>

// Macros para acesso a registradores
#define REG(cpu, idx) (*((uint64_t*)&(cpu)->regs.rax + (idx)))

// Tabela de mnemônicos para debug
static const char* opcode_names[46] = {
    "NOP", "MOV_REG_IMM", "MOV_REG_REG", "MOV_REG_MEM", "MOV_MEM_REG",
    "ADD", "SUB", "MUL", "DIV", "AND", "OR", "XOR", "NOT", "SHL", "SHR",
    "CMP", "JMP", "JZ", "JNZ", "JE", "JNE", "JG", "JL", "CALL", "RET",
    "PUSH", "POP", "INC", "DEC", "OUTB", "INB", "INT", "IRET", "CLI", "STI",
    "LGDT", "LIDT", "IN", "OUT", "HLT", "LEA", "TEST", "NEG", "SYSCALL",
    "SYSRET", "MOVZX"
};

Instruction decode_instruction(Manus64* cpu, MemorySystem* mem) {
    Instruction instr = {0};
    
    if (!cpu || !mem || cpu->regs.rip >= MEMORY_SIZE) {
        return instr;
    }
    
    instr.opcode = (Opcode)memory_read8(mem, cpu->regs.rip++);
    
    switch (instr.opcode) {
        case OP_NOP:
        case OP_HLT:
        case OP_RET:
        case OP_IRET:
        case OP_CLI:
        case OP_STI:
        case OP_SYSCALL:
        case OP_SYSRET:
            // Sem operandos
            break;
            
        case OP_MOV_REG_IMM:
        case OP_LEA:
            instr.reg1 = memory_read8(mem, cpu->regs.rip++);
            instr.imm = memory_read64(mem, cpu->regs.rip);
            cpu->regs.rip += 8;
            instr.has_imm = true;
            break;
            
        case OP_MOV_REG_REG:
        case OP_ADD:
        case OP_SUB:
        case OP_MUL:
        case OP_DIV:
        case OP_AND:
        case OP_OR:
        case OP_XOR:
        case OP_CMP:
        case OP_TEST:
        case OP_MOVZX:
            instr.reg1 = memory_read8(mem, cpu->regs.rip++);
            instr.reg2 = memory_read8(mem, cpu->regs.rip++);
            break;
            
        case OP_MOV_REG_MEM:
        case OP_MOV_MEM_REG:
            instr.reg1 = memory_read8(mem, cpu->regs.rip++);
            instr.mem_addr = memory_read64(mem, cpu->regs.rip);
            cpu->regs.rip += 8;
            instr.has_mem = true;
            break;
            
        case OP_INC:
        case OP_DEC:
        case OP_NOT:
        case OP_NEG:
	case OP_PUSH:
case OP_POP:
    instr.reg1 = memory_read8(mem, cpu->regs.rip++);
    // Verificar se é um registrador válido
    if (instr.reg1 > 15) {
        // Registrador inválido
        instr.reg1 = 0;  // Default para RAX
    }
    break;
            
        case OP_JMP:
        case OP_JZ:
        case OP_JNZ:
        case OP_JE:
        case OP_JNE:
        case OP_JG:
        case OP_JL:
        case OP_CALL:
            instr.mem_addr = memory_read64(mem, cpu->regs.rip);
            cpu->regs.rip += 8;
            instr.has_mem = true;
            break;
            
        case OP_OUTB:
        case OP_INB:
            instr.port = memory_read16(mem, cpu->regs.rip);
            cpu->regs.rip += 2;
            instr.has_port = true;
            break;
            
        case OP_INT:
            instr.imm = memory_read8(mem, cpu->regs.rip++);
            instr.has_imm = true;
            break;
            
        case OP_IN:
        case OP_OUT:
            instr.reg1 = memory_read8(mem, cpu->regs.rip++);
            instr.port = memory_read16(mem, cpu->regs.rip);
            cpu->regs.rip += 2;
            instr.has_port = true;
            break;
            
        case OP_LGDT:
        case OP_LIDT:
            instr.mem_addr = memory_read64(mem, cpu->regs.rip);
            cpu->regs.rip += 8;
            instr.has_mem = true;
            break;
            
        case OP_SHL:
        case OP_SHR:
            instr.reg1 = memory_read8(mem, cpu->regs.rip++);
            instr.imm = memory_read8(mem, cpu->regs.rip++);
            instr.has_imm = true;
            break;
            
        default:
            // Instrução desconhecida
            break;
    }
    
    return instr;
}

bool execute_instruction(ExecutionContext* ctx, Instruction* instr) {
    if (!ctx || !instr) return false;
    
    Manus64* cpu = ctx->cpu;
    MemorySystem* mem = ctx->memory;
    IOSystem* io = ctx->io;
    
    // Debug: mostrar instrução
    if (instr->opcode < 46) {
        printf("0x%016lx: %s ", cpu->regs.rip - 1, opcode_names[instr->opcode]);
        if (instr->has_imm) printf("0x%lx", instr->imm);
        if (instr->has_mem) printf("[0x%lx]", instr->mem_addr);
        if (instr->has_port) printf("0x%x", instr->port);
        if (instr->reg1 != 0) printf(" r%d", instr->reg1);
        if (instr->reg2 != 0) printf(" r%d", instr->reg2);
        printf("\n");
    }
    
    switch (instr->opcode) {
        case OP_NOP:
            break;
            
        case OP_HLT:
            cpu->running = false;
            printf("CPU Halted\n");
            break;
            
        case OP_RET:
            cpu->running = false;  // Simplificado: termina execução
            break;
            
        case OP_MOV_REG_IMM:
            if (instr->reg1 <= 15) {
                REG(cpu, instr->reg1) = instr->imm;
            }
            break;
            
        case OP_MOV_REG_REG:
            if (instr->reg1 <= 15 && instr->reg2 <= 15) {
                REG(cpu, instr->reg1) = REG(cpu, instr->reg2);
            }
            break;
            
        case OP_MOV_REG_MEM:
            if (instr->reg1 <= 15) {
                REG(cpu, instr->reg1) = memory_read64(mem, instr->mem_addr);
            }
            break;
            
        case OP_MOV_MEM_REG:
            if (instr->reg1 <= 15) {
                memory_write64(mem, instr->mem_addr, REG(cpu, instr->reg1));
            }
            break;
            
        case OP_ADD:
            if (instr->reg1 <= 15 && instr->reg2 <= 15) {
                uint64_t a = REG(cpu, instr->reg1);
                uint64_t b = REG(cpu, instr->reg2);
                REG(cpu, instr->reg1) = a + b;
                
                // Atualizar flags
                update_flags_arithmetic(cpu, a + b, a, b, false);
            }
            break;
            
        case OP_SUB:
            if (instr->reg1 <= 15 && instr->reg2 <= 15) {
                uint64_t a = REG(cpu, instr->reg1);
                uint64_t b = REG(cpu, instr->reg2);
                REG(cpu, instr->reg1) = a - b;
                
                // Atualizar flags
                update_flags_arithmetic(cpu, a - b, a, b, true);
            }
            break;
            
        case OP_PUSH:
            if (instr->reg1 <= 15) {
                cpu->regs.rsp -= 8;
                memory_write64(mem, cpu->regs.rsp, REG(cpu, instr->reg1));
            }
            break;
            
        case OP_POP:
            if (instr->reg1 <= 15) {
                REG(cpu, instr->reg1) = memory_read64(mem, cpu->regs.rsp);
                cpu->regs.rsp += 8;
            }
            break;
            
        case OP_INC:
            if (instr->reg1 <= 15) {
                REG(cpu, instr->reg1)++;
                update_flags_arithmetic(cpu, REG(cpu, instr->reg1), 
                                       REG(cpu, instr->reg1) - 1, 1, false);
            }
            break;
            
        case OP_DEC:
            if (instr->reg1 <= 15) {
                REG(cpu, instr->reg1)--;
                update_flags_arithmetic(cpu, REG(cpu, instr->reg1),
                                       REG(cpu, instr->reg1) + 1, 1, true);
            }
            break;
            
        case OP_OUTB:
            if (io) {
                io_outb(io, instr->port, cpu->regs.rax & 0xFF);
            }
            break;
            
        case OP_INB:
            if (io) {
                cpu->regs.rax = io_inb(io, instr->port);
            }
            break;
            
        case OP_JMP:
            cpu->regs.rip = instr->mem_addr;
            break;
            
        case OP_JZ:
            if ((cpu->regs.rflags & FLAG_ZF) != 0) {
                cpu->regs.rip = instr->mem_addr;
            }
            break;
            
        case OP_JNZ:
            if ((cpu->regs.rflags & FLAG_ZF) == 0) {
                cpu->regs.rip = instr->mem_addr;
            }
            break;
            
        case OP_CALL:
            cpu->regs.rsp -= 8;
            memory_write64(mem, cpu->regs.rsp, cpu->regs.rip);
            cpu->regs.rip = instr->mem_addr;
            break;
            
        case OP_CLI:
            cpu->interrupt_enabled = false;
            break;
            
        case OP_STI:
            cpu->interrupt_enabled = true;
            break;
            
        case OP_INT:
            trigger_irq(cpu, (uint8_t)instr->imm);
            break;
            
        case OP_AND:
            if (instr->reg1 <= 15 && instr->reg2 <= 15) {
                REG(cpu, instr->reg1) &= REG(cpu, instr->reg2);
                update_flags_logical(cpu, REG(cpu, instr->reg1));
            }
            break;
            
        case OP_OR:
            if (instr->reg1 <= 15 && instr->reg2 <= 15) {
                REG(cpu, instr->reg1) |= REG(cpu, instr->reg2);
                update_flags_logical(cpu, REG(cpu, instr->reg1));
            }
            break;
            
        case OP_XOR:
            if (instr->reg1 <= 15 && instr->reg2 <= 15) {
                REG(cpu, instr->reg1) ^= REG(cpu, instr->reg2);
                update_flags_logical(cpu, REG(cpu, instr->reg1));
            }
            break;
            
        case OP_NOT:
            if (instr->reg1 <= 15) {
                REG(cpu, instr->reg1) = ~REG(cpu, instr->reg1);
                // NOT não afeta flags na arquitetura x86
            }
            break;
            
        case OP_CMP:
            if (instr->reg1 <= 15 && instr->reg2 <= 15) {
                uint64_t a = REG(cpu, instr->reg1);
                uint64_t b = REG(cpu, instr->reg2);
                update_flags_arithmetic(cpu, a - b, a, b, true);
            }
            break;
            
        default:
            printf("Instrução não implementada: %d\n", instr->opcode);
            trigger_exception(cpu, EXC_INVALID_OP);
            return false;
    }
    
    return true;
}

// Funções auxiliares
uint64_t get_operand_value(Manus64* cpu, uint8_t reg) {
    if (reg <= 15) {
        return REG(cpu, reg);
    }
    return 0;
}

void set_operand_value(Manus64* cpu, uint8_t reg, uint64_t value) {
    if (reg <= 15) {
        REG(cpu, reg) = value;
    }
}

uint64_t calculate_effective_address(Manus64* cpu, Instruction* instr) {
    // Implementação básica - endereço direto
    return instr->mem_addr;
}

void update_flags_arithmetic(Manus64* cpu, uint64_t result, 
                            uint64_t a, uint64_t b, bool is_subtraction) {
    // Zero flag
    if (result == 0) {
        cpu->regs.rflags |= FLAG_ZF;
    } else {
        cpu->regs.rflags &= ~FLAG_ZF;
    }
    
    // Sign flag (bit mais significativo)
    if (result & (1ULL << 63)) {
        cpu->regs.rflags |= FLAG_SF;
    } else {
        cpu->regs.rflags &= ~FLAG_SF;
    }
    
    // Carry flag
    if (is_subtraction) {
        // Para subtração: carry = borrow
        if (b > a) {
            cpu->regs.rflags |= FLAG_CF;
        } else {
            cpu->regs.rflags &= ~FLAG_CF;
        }
    } else {
        // Para adição: carry = overflow de unsigned
        if (result < a) {  // Se resultado é menor que a, ocorreu carry
            cpu->regs.rflags |= FLAG_CF;
        } else {
            cpu->regs.rflags &= ~FLAG_CF;
        }
    }
}

void update_flags_logical(Manus64* cpu, uint64_t result) {
    // Zero flag
    if (result == 0) {
        cpu->regs.rflags |= FLAG_ZF;
    } else {
        cpu->regs.rflags &= ~FLAG_ZF;
    }
    
    // Sign flag
    if (result & (1ULL << 63)) {
        cpu->regs.rflags |= FLAG_SF;
    } else {
        cpu->regs.rflags &= ~FLAG_SF;
    }
    
    // Clear carry flag para operações lógicas
    cpu->regs.rflags &= ~FLAG_CF;
}
