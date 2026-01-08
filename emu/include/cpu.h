#ifndef CPU_H
#define CPU_H

#include "common.h"

// Registradores da CPU
typedef struct {
    uint64_t rax, rbx, rcx, rdx;
    uint64_t rsi, rdi, rbp, rsp;
    uint64_t r8, r9, r10, r11;
    uint64_t r12, r13, r14, r15;
    uint64_t rip;
    uint64_t rflags;
    uint16_t cs, ds, es, fs, gs, ss;
} Registers;

// Estrutura principal da CPU
typedef struct {
    Registers regs;
    GDTEntry gdt[GDT_SIZE];
    IDTEntry idt[IDT_SIZE];
    bool running;
    bool interrupt_enabled;
    uint8_t pending_irq;
    uint64_t timer_counter;
    void* memory;
    uint8_t* ports;
} Manus64;

// Funções públicas
Manus64* cpu_create(void);
void cpu_destroy(Manus64* cpu);
void cpu_init(Manus64* cpu);
void cpu_reset(Manus64* cpu);
bool cpu_execute(Manus64* cpu);
void cpu_run(Manus64* cpu, uint64_t cycles);
void cpu_dump_registers(const Manus64* cpu);
uint64_t* cpu_get_register(Manus64* cpu, Register reg);

// Interrupções e exceções
void trigger_exception(Manus64* cpu, Exception exc);
void trigger_irq(Manus64* cpu, uint8_t irq);
void handle_interrupt(Manus64* cpu);

// Utilitários
bool check_flag(Manus64* cpu, uint64_t flag);
void set_flag(Manus64* cpu, uint64_t flag, bool value);
uint64_t sign_extend(uint64_t value, int bits);

#endif // CPU_H
