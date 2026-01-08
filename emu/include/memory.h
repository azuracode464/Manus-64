#ifndef MEMORY_H
#define MEMORY_H

#include "common.h"

typedef struct {
    uint8_t* data;
    size_t size;
    uint64_t base_address;
} MemoryRegion;

typedef struct {
    uint8_t* main_memory;
    size_t total_size;
    
    // Memória mapeada de I/O
    uint8_t* vga_memory;
    uint8_t* mmio_regions;
    int num_mmio_regions;
    
    // Proteções
    uint8_t* protection_bits;
    bool memory_protection_enabled;
} MemorySystem;

// Funções públicas
MemorySystem* memory_create(size_t size);
void memory_destroy(MemorySystem* mem);
void memory_reset(MemorySystem* mem);

// Leitura/escrita
uint8_t memory_read8(MemorySystem* mem, uint64_t addr);
uint16_t memory_read16(MemorySystem* mem, uint64_t addr);
uint32_t memory_read32(MemorySystem* mem, uint64_t addr);
uint64_t memory_read64(MemorySystem* mem, uint64_t addr);

void memory_write8(MemorySystem* mem, uint64_t addr, uint8_t value);
void memory_write16(MemorySystem* mem, uint64_t addr, uint16_t value);
void memory_write32(MemorySystem* mem, uint64_t addr, uint32_t value);
void memory_write64(MemorySystem* mem, uint64_t addr, uint64_t value);

// Utilitários
void memory_load_file(MemorySystem* mem, const char* filename, uint64_t addr);
void memory_dump(MemorySystem* mem, uint64_t start, uint64_t end);
bool memory_validate_address(MemorySystem* mem, uint64_t addr, size_t size);

// Memória mapeada de I/O
void memory_map_region(MemorySystem* mem, uint64_t addr, size_t size, 
                      uint8_t* buffer, bool writable);
void memory_unmap_region(MemorySystem* mem, uint64_t addr);

#endif // MEMORY_H
