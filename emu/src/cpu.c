#include "cpu.h"
#include "memory.h"
#include "io.h"
#include "instructions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Manus64* cpu_create(void) {
    Manus64* cpu = calloc(1, sizeof(Manus64));
    if (!cpu) return NULL;
    
    cpu_init(cpu);
    return cpu;
}

void cpu_destroy(Manus64* cpu) {
    if (!cpu) return;
    free(cpu->ports);
    free(cpu);
}

void cpu_init(Manus64* cpu) {
    memset(cpu, 0, sizeof(Manus64));
    
    cpu->regs.rsp = MEMORY_SIZE - 0x1000;
    cpu->regs.rbp = cpu->regs.rsp;
    cpu->running = true;
    cpu->interrupt_enabled = false;
    cpu->pending_irq = 0;
    cpu->timer_counter = 0;
    
    cpu->ports = calloc(65536, 1);
    
    // Inicializar GDT básico
    memset(cpu->gdt, 0, sizeof(cpu->gdt));
    
    // Segmento nulo (index 0)
    cpu->gdt[0].limit_low = 0;
    cpu->gdt[0].access = 0;
    cpu->gdt[0].granularity = 0;
    
    // Segmento de código (index 1)
    cpu->gdt[1].limit_low = 0xFFFF;
    cpu->gdt[1].access = 0x9A;  // Presente, anel 0, código, executável, leitura
    cpu->gdt[1].granularity = 0xCF;  // 4K granularidade, 32-bit, limite 0xFFFFF
    
    // Segmento de dados (index 2)
    cpu->gdt[2].limit_low = 0xFFFF;
    cpu->gdt[2].access = 0x92;  // Presente, anel 0, dados, leitura/escrita
    cpu->gdt[2].granularity = 0xCF;
    
    // Inicializar IDT
    memset(cpu->idt, 0, sizeof(cpu->idt));
    
    // Configurar CS e DS
    cpu->regs.cs = 0x08;  // GDT[1] com RPL 0
    cpu->regs.ds = 0x10;  // GDT[2] com RPL 0
    cpu->regs.es = 0x10;
    cpu->regs.fs = 0x10;
    cpu->regs.gs = 0x10;
    cpu->regs.ss = 0x10;
}

void cpu_reset(Manus64* cpu) {
    cpu_init(cpu);
}

bool cpu_execute(Manus64* cpu) {
    if (!cpu->running) return false;
    if (cpu->regs.rip >= MEMORY_SIZE) {
        trigger_exception(cpu, EXC_GENERAL_PROTECTION);
        return false;
    }
    
    return true;
}

void cpu_run(Manus64* cpu, uint64_t cycles) {
    for (uint64_t i = 0; i < cycles && cpu->running; i++) {
        if (!cpu_execute(cpu)) break;
        
        // Simular timer
        cpu->timer_counter++;
        if (cpu->timer_counter % 1000 == 0) {
            trigger_irq(cpu, IRQ_TIMER);
        }
    }
}

void cpu_dump_registers(const Manus64* cpu) {
    printf("\n=== Estado dos Registradores ===\n");
    printf("RIP: 0x%016lx\n", cpu->regs.rip);
    printf("RAX: 0x%016lx  RBX: 0x%016lx\n", cpu->regs.rax, cpu->regs.rbx);
    printf("RCX: 0x%016lx  RDX: 0x%016lx\n", cpu->regs.rcx, cpu->regs.rdx);
    printf("RSI: 0x%016lx  RDI: 0x%016lx\n", cpu->regs.rsi, cpu->regs.rdi);
    printf("RBP: 0x%016lx  RSP: 0x%016lx\n", cpu->regs.rbp, cpu->regs.rsp);
    printf("R8:  0x%016lx  R9:  0x%016lx\n", cpu->regs.r8, cpu->regs.r9);
    printf("R10: 0x%016lx  R11: 0x%016lx\n", cpu->regs.r10, cpu->regs.r11);
    printf("R12: 0x%016lx  R13: 0x%016lx\n", cpu->regs.r12, cpu->regs.r13);
    printf("R14: 0x%016lx  R15: 0x%016lx\n", cpu->regs.r14, cpu->regs.r15);
    printf("RFLAGS: 0x%016lx\n", cpu->regs.rflags);
    printf("CS: 0x%04x  DS: 0x%04x  ES: 0x%04x\n", 
           cpu->regs.cs, cpu->regs.ds, cpu->regs.es);
    printf("FS: 0x%04x  GS: 0x%04x  SS: 0x%04x\n",
           cpu->regs.fs, cpu->regs.gs, cpu->regs.ss);
    printf("Interrupções: %s\n", cpu->interrupt_enabled ? "Habilitadas" : "Desabilitadas");
    printf("Executando: %s\n", cpu->running ? "Sim" : "Não");
}

uint64_t* cpu_get_register(Manus64* cpu, Register reg) {
    switch (reg) {
        case REG_RAX: return &cpu->regs.rax;
        case REG_RBX: return &cpu->regs.rbx;
        case REG_RCX: return &cpu->regs.rcx;
        case REG_RDX: return &cpu->regs.rdx;
        case REG_RSI: return &cpu->regs.rsi;
        case REG_RDI: return &cpu->regs.rdi;
        case REG_RBP: return &cpu->regs.rbp;
        case REG_RSP: return &cpu->regs.rsp;
        case REG_R8:  return &cpu->regs.r8;
        case REG_R9:  return &cpu->regs.r9;
        case REG_R10: return &cpu->regs.r10;
        case REG_R11: return &cpu->regs.r11;
        case REG_R12: return &cpu->regs.r12;
        case REG_R13: return &cpu->regs.r13;
        case REG_R14: return &cpu->regs.r14;
        case REG_R15: return &cpu->regs.r15;
        default: return NULL;
    }
}

void trigger_exception(Manus64* cpu, Exception exc) {
    if (exc >= 16) return;
    
    // Salvar estado na pilha
    cpu->regs.rsp -= 8;
    // write_mem64(cpu, cpu->regs.rsp, cpu->regs.rflags);
    cpu->regs.rsp -= 8;
    // write_mem64(cpu, cpu->regs.rsp, cpu->regs.rip);
    
    // Pular para handler
    uint64_t handler = cpu->idt[exc].offset_low |
                      ((uint64_t)cpu->idt[exc].offset_mid << 16) |
                      ((uint64_t)cpu->idt[exc].offset_high << 32);
    
    if (handler != 0) {
        cpu->regs.rip = handler;
    } else {
        cpu->running = false;
    }
}

void trigger_irq(Manus64* cpu, uint8_t irq) {
    if (!cpu->interrupt_enabled) {
        cpu->pending_irq = irq;
        return;
    }
    
    // Salvar estado
    cpu->regs.rsp -= 8;
    // write_mem64(cpu, cpu->regs.rsp, cpu->regs.rflags);
    cpu->regs.rsp -= 8;
    // write_mem64(cpu, cpu->regs.rsp, cpu->regs.rip);
    
    // Chamar handler
    uint64_t handler = cpu->idt[irq].offset_low |
                      ((uint64_t)cpu->idt[irq].offset_mid << 16) |
                      ((uint64_t)cpu->idt[irq].offset_high << 32);
    
    if (handler != 0) {
        cpu->regs.rip = handler;
        cpu->interrupt_enabled = false;
    }
}

bool check_flag(Manus64* cpu, uint64_t flag) {
    return (cpu->regs.rflags & flag) != 0;
}

void set_flag(Manus64* cpu, uint64_t flag, bool value) {
    if (value) {
        cpu->regs.rflags |= flag;
    } else {
        cpu->regs.rflags &= ~flag;
    }
}

uint64_t sign_extend(uint64_t value, int bits) {
    if (bits >= 64) return value;
    
    uint64_t mask = 1ULL << (bits - 1);
    if (value & mask) {
        // Extensão de sinal para 64 bits
        uint64_t sign_ext = ~((1ULL << bits) - 1);
        return value | sign_ext;
    }
    return value;
}
