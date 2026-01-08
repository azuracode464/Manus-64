#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

MemorySystem* memory_create(size_t size) {
    MemorySystem* mem = calloc(1, sizeof(MemorySystem));
    if (!mem) return NULL;
    
    mem->total_size = size;
    mem->main_memory = calloc(size, 1);
    if (!mem->main_memory) {
        free(mem);
        return NULL;
    }
    
    // Inicializar memória VGA (text mode)
    mem->vga_memory = mem->main_memory + VGA_MEMORY;
    
    // Inicializar bits de proteção
    mem->protection_bits = calloc(size, 1);
    
    return mem;
}

void memory_destroy(MemorySystem* mem) {
    if (!mem) return;
    
    free(mem->main_memory);
    free(mem->protection_bits);
    free(mem->mmio_regions);
    free(mem);
}

void memory_reset(MemorySystem* mem) {
    if (!mem) return;
    
    memset(mem->main_memory, 0, mem->total_size);
    memset(mem->protection_bits, 0, mem->total_size);
}

// Funções de leitura
uint8_t memory_read8(MemorySystem* mem, uint64_t addr) {
    if (!memory_validate_address(mem, addr, 1)) return 0;
    return mem->main_memory[addr];
}

uint16_t memory_read16(MemorySystem* mem, uint64_t addr) {
    if (!memory_validate_address(mem, addr, 2)) return 0;
    return *(uint16_t*)(mem->main_memory + addr);
}

uint32_t memory_read32(MemorySystem* mem, uint64_t addr) {
    if (!memory_validate_address(mem, addr, 4)) return 0;
    return *(uint32_t*)(mem->main_memory + addr);
}

uint64_t memory_read64(MemorySystem* mem, uint64_t addr) {
    if (!memory_validate_address(mem, addr, 8)) return 0;
    return *(uint64_t*)(mem->main_memory + addr);
}

// Funções de escrita
void memory_write8(MemorySystem* mem, uint64_t addr, uint8_t value) {
    if (!memory_validate_address(mem, addr, 1)) return;
    
    if (mem->protection_bits[addr] & 0x01) {
        fprintf(stderr, "Erro: Tentativa de escrita em memória protegida em 0x%lx\n", addr);
        return;
    }
    
    mem->main_memory[addr] = value;
}

void memory_write16(MemorySystem* mem, uint64_t addr, uint16_t value) {
    if (!memory_validate_address(mem, addr, 2)) return;
    
    for (size_t i = 0; i < 2; i++) {
        if (mem->protection_bits[addr + i] & 0x01) {
            fprintf(stderr, "Erro: Tentativa de escrita em memória protegida em 0x%lx\n", addr + i);
            return;
        }
    }
    
    *(uint16_t*)(mem->main_memory + addr) = value;
}

void memory_write32(MemorySystem* mem, uint64_t addr, uint32_t value) {
    if (!memory_validate_address(mem, addr, 4)) return;
    
    for (size_t i = 0; i < 4; i++) {
        if (mem->protection_bits[addr + i] & 0x01) {
            fprintf(stderr, "Erro: Tentativa de escrita em memória protegida em 0x%lx\n", addr + i);
            return;
        }
    }
    
    *(uint32_t*)(mem->main_memory + addr) = value;
}

void memory_write64(MemorySystem* mem, uint64_t addr, uint64_t value) {
    if (!memory_validate_address(mem, addr, 8)) return;
    
    for (size_t i = 0; i < 8; i++) {
        if (mem->protection_bits[addr + i] & 0x01) {
            fprintf(stderr, "Erro: Tentativa de escrita em memória protegida em 0x%lx\n", addr + i);
            return;
        }
    }
    
    *(uint64_t*)(mem->main_memory + addr) = value;
}

// Utilitários
void memory_load_file(MemorySystem* mem, const char* filename, uint64_t addr) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "Erro ao abrir %s: %s\n", filename, strerror(errno));
        return;
    }
    
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    if (!memory_validate_address(mem, addr, size)) {
        fclose(f);
        return;
    }
    
    fread(mem->main_memory + addr, 1, size, f);
    fclose(f);
    
    printf("Arquivo '%s' (%ld bytes) carregado em 0x%lx\n", filename, size, addr);
}

void memory_dump(MemorySystem* mem, uint64_t start, uint64_t end) {
    if (end > mem->total_size) end = mem->total_size;
    if (start >= end) return;
    
    printf("Dump de memória 0x%lx - 0x%lx:\n", start, end - 1);
    
    for (uint64_t addr = start; addr < end; addr += 16) {
        printf("0x%08lx: ", addr);
        
        for (int i = 0; i < 16; i++) {
            if (addr + i < end) {
                printf("%02x ", mem->main_memory[addr + i]);
            } else {
                printf("   ");
            }
        }
        
        printf(" | ");
        for (int i = 0; i < 16; i++) {
            if (addr + i < end) {
                char c = mem->main_memory[addr + i];
                printf("%c", (c >= 32 && c < 127) ? c : '.');
            }
        }
        printf("\n");
    }
}

bool memory_validate_address(MemorySystem* mem, uint64_t addr, size_t size) {
    if (!mem) return false;
    
    // Verificar overflow
    if (addr + size < addr) {
        fprintf(stderr, "Erro: Overflow de endereço em 0x%lx (tamanho: %zu)\n", addr, size);
        return false;
    }
    
    // Verificar limites
    if (addr + size > mem->total_size) {
        fprintf(stderr, "Erro: Acesso fora dos limites da memória em 0x%lx (tamanho: %zu, limite: 0x%lx)\n", 
                addr, size, mem->total_size);
        return false;
    }
    
    return true;
}

void memory_map_region(MemorySystem* mem, uint64_t addr, size_t size, 
                      uint8_t* buffer, bool writable) {
    // Implementação simplificada de MMIO
    // Em uma implementação real, seria necessário redirecionar
    // as leituras/escritas para funções callback
    printf("Região MMIO mapeada em 0x%lx (tamanho: %zu)\n", addr, size);
}

void memory_unmap_region(MemorySystem* mem, uint64_t addr) {
    printf("Região MMIO desmapeada em 0x%lx\n", addr);
}
