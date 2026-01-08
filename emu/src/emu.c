#include "cpu.h"
#include "memory.h"
#include "io.h"
#include "instructions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

static Manus64* cpu = NULL;
static MemorySystem* memory = NULL;
static IOSystem* io = NULL;
static ExecutionContext ctx = {0};

// Manipulador de sinais
static void handle_signal(int sig) {
    printf("\nSinal %d recebido, desligando...\n", sig);
    if (cpu) cpu->running = false;
}

// Função para carregar programa
static void load_program(const char* filename) {
    printf("Carregando programa '%s'...\n", filename);
    
    // Carregar em 0x1000 (padrão)
    memory_load_file(memory, filename, 0x1000);
    cpu->regs.rip = 0x1000;
}

// Execução passo a passo (para debug)
static void single_step(void) {
    Instruction instr = decode_instruction(cpu, memory);
    printf("RIP=0x%016lx: ", cpu->regs.rip);
    
    bool success = execute_instruction(&ctx, &instr);
    if (!success) {
        printf("Erro na execução da instrução\n");
        cpu->running = false;
    }
}

// Modo execução contínua
static void run_continuous(uint64_t cycles) {
    for (uint64_t i = 0; i < cycles && cpu->running; i++) {
        if (!cpu_execute(cpu)) break;
        
        // Decodificar e executar instrução
        Instruction instr = decode_instruction(cpu, memory);
        execute_instruction(&ctx, &instr);
        
        // Atualizar timer
        cpu->timer_counter++;
        if (cpu->timer_counter % 1000 == 0) {
            trigger_irq(cpu, IRQ_TIMER);
        }
    }
}

int main(int argc, char** argv) {
    // Configurar manipuladores de sinal
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);
    
    // Inicializar sistemas
    memory = memory_create(MEMORY_SIZE);
    if (!memory) {
        fprintf(stderr, "Erro ao criar sistema de memória\n");
        return 1;
    }
    
    io = io_create();
    if (!io) {
        fprintf(stderr, "Erro ao criar sistema de I/O\n");
        memory_destroy(memory);
        return 1;
    }
    
    cpu = cpu_create();
    if (!cpu) {
        fprintf(stderr, "Erro ao criar CPU\n");
        memory_destroy(memory);
        io_destroy(io);
        return 1;
    }
    
    // Configurar contexto de execução
    ctx.cpu = cpu;
    ctx.memory = memory;
    ctx.io = io;
    ctx.stop_execution = false;
    
    // Verificar argumentos
    if (argc < 2) {
        printf("=== Emulador Manus-64 ===\n");
        printf("Uso: %s <arquivo.bin> [opções]\n", argv[0]);
        printf("Opções:\n");
        printf("  -s     Modo passo a passo\n");
        printf("  -c N   Executar N ciclos\n");
        printf("  -d     Dump de memória após execução\n");
        
        memory_destroy(memory);
        io_destroy(io);
        cpu_destroy(cpu);
        return 1;
    }
    
    // Carregar programa
    load_program(argv[1]);
    
    // Processar opções
    bool step_mode = false;
    uint64_t cycles = 1000000;
    bool dump_memory = false;
    
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-s") == 0) {
            step_mode = true;
        } else if (strcmp(argv[i], "-c") == 0 && i + 1 < argc) {
            cycles = strtoull(argv[++i], NULL, 0);
        } else if (strcmp(argv[i], "-d") == 0) {
            dump_memory = true;
        }
    }
    
    printf("\nIniciando execução...\n");
    printf("RIP inicial: 0x%lx\n", cpu->regs.rip);
    printf("RSP inicial: 0x%lx\n", cpu->regs.rsp);
    
    // Executar
    if (step_mode) {
        printf("\nModo passo a passo. Pressione Enter para cada instrução.\n");
        printf("Digite 'q' para sair, 'r' para mostrar registradores.\n");
        
        char cmd[256];
        while (cpu->running) {
            printf("\n> ");
            if (!fgets(cmd, sizeof(cmd), stdin)) break;
            
            if (cmd[0] == 'q') break;
            if (cmd[0] == 'r') {
                cpu_dump_registers(cpu);
                continue;
            }
            
            single_step();
        }
    } else {
        run_continuous(cycles);
    }
    
    // Resultado final
    printf("\n=== Execução finalizada ===\n");
    cpu_dump_registers(cpu);
    
    if (dump_memory) {
        printf("\n");
        memory_dump(memory, 0x1000, 0x1100);
    }
    
    // Liberar recursos
    memory_destroy(memory);
    io_destroy(io);
    cpu_destroy(cpu);
    
    return 0;
}
