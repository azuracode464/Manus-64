#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

IOSystem* io_create(void) {
    IOSystem* io = calloc(1, sizeof(IOSystem));
    if (!io) return NULL;
    
    io_reset(io);
    return io;
}

void io_destroy(IOSystem* io) {
    if (!io) return;
    
    if (io->ide.buffer) {
        free(io->ide.buffer);
    }
    free(io);
}

void io_reset(IOSystem* io) {
    if (!io) return;
    
    memset(io->ports, 0, sizeof(io->ports));
    
    // Reset PIC
    io->pic_master_command = 0;
    io->pic_master_data = 0;
    io->pic_slave_command = 0;
    io->pic_slave_data = 0;
    io->pic_master_mask = 0xFF;  // Todas IRQs mascaradas
    io->pic_slave_mask = 0xFF;
    
    // Reset serial
    io->serial.data = 0;
    io->serial.ready = false;
    io->serial.interrupt_enabled = false;
    
    // Reset keyboard
    io->keyboard.scancode = 0;
    io->keyboard.data_available = false;
    io->keyboard.interrupt_enabled = false;
    
    // Reset timer
    io->timer.counter = 0;
    io->timer.divisor = 1193182;  // 1.193182 MHz
    io->timer.interrupt_enabled = false;
    
    // Reset IDE
    io->ide.command = 0;
    io->ide.status = 0;
    io->ide.sector_count = 0;
    io->ide.lba = 0;
    
    if (io->ide.buffer) {
        free(io->ide.buffer);
    }
    io->ide.buffer = calloc(512, 1);  // Buffer de um setor
    io->ide.buffer_size = 512;
    
    io->interrupts_enabled = false;
}

// Operações de I/O
uint8_t io_inb(IOSystem* io, uint16_t port) {
    if (!io) return 0;
    
    switch (port) {
        case PORT_SERIAL_DATA:
            return io->serial.data;
            
        case PORT_KEYBOARD_DATA:
            if (io->keyboard.data_available) {
                io->keyboard.data_available = false;
                return io->keyboard.scancode;
            }
            return 0;
            
        case PORT_KEYBOARD_STATUS:
            return io->keyboard.data_available ? 0x01 : 0x00;
            
        case PORT_TIMER:
            return (uint8_t)(io->timer.counter & 0xFF);
            
        case PORT_IDE_DATA:
            return io->ide.buffer[io->ide.lba % io->ide.buffer_size];
            
        case PORT_IDE_ERROR:
            return 0;  // Sem erros
            
        case PORT_IDE_SECTOR:
            return io->ide.sector_count;
            
        case PORT_IDE_COMMAND:
            return io->ide.status;
            
        case PORT_PIC_MASTER_CMD:
            return io->pic_master_command;
            
        case PORT_PIC_MASTER_DATA:
            return io->pic_master_data;
            
        case PORT_PIC_SLAVE_CMD:
            return io->pic_slave_command;
            
        case PORT_PIC_SLAVE_DATA:
            return io->pic_slave_data;
            
        default:
            if (port < sizeof(io->ports)) {
                return io->ports[port];
            }
            return 0;
    }
}

uint16_t io_inw(IOSystem* io, uint16_t port) {
    if (!io) return 0;
    
    uint16_t value = io_inb(io, port);
    value |= (uint16_t)io_inb(io, port + 1) << 8;
    return value;
}

uint32_t io_ind(IOSystem* io, uint16_t port) {
    if (!io) return 0;
    
    uint32_t value = io_inb(io, port);
    value |= (uint32_t)io_inb(io, port + 1) << 8;
    value |= (uint32_t)io_inb(io, port + 2) << 16;
    value |= (uint32_t)io_inb(io, port + 3) << 24;
    return value;
}

void io_outb(IOSystem* io, uint16_t port, uint8_t value) {
    if (!io) return;
    
    switch (port) {
        case PORT_SERIAL_DATA:
            io->serial.data = value;
            printf("%c", value);  // Output para console
            fflush(stdout);
            break;
            
        case PORT_KEYBOARD_DATA:
            // Escrita para teclado não suportada
            break;
            
        case PORT_KEYBOARD_STATUS:
            // Controle de teclado
            if (value & 0x01) {
                io->keyboard.interrupt_enabled = true;
            }
            break;
            
        case PORT_TIMER:
            io->timer.divisor = (io->timer.divisor & 0xFF00) | value;
            break;
            
        case PORT_IDE_DATA:
            if (io->ide.lba < io->ide.buffer_size) {
                io->ide.buffer[io->ide.lba] = value;
                io->ide.lba++;
            }
            break;
            
        case PORT_IDE_SECTOR:
            io->ide.sector_count = value;
            break;
            
        case PORT_IDE_COMMAND:
            io->ide.command = value;
            // Simular execução de comando
            if (value == 0x20) {  // READ SECTORS
                io->ide.status = 0x40;  // DRDY
            } else if (value == 0x30) {  // WRITE SECTORS
                io->ide.status = 0x40;  // DRDY
            } else {
                io->ide.status = 0;
            }
            break;
            
        case PORT_PIC_MASTER_CMD:
            io->pic_master_command = value;
            break;
            
        case PORT_PIC_MASTER_DATA:
            io->pic_master_data = value;
            io->pic_master_mask = value;
            break;
            
        case PORT_PIC_SLAVE_CMD:
            io->pic_slave_command = value;
            break;
            
        case PORT_PIC_SLAVE_DATA:
            io->pic_slave_data = value;
            io->pic_slave_mask = value;
            break;
            
        default:
            if (port < sizeof(io->ports)) {
                io->ports[port] = value;
            }
            break;
    }
}

void io_outw(IOSystem* io, uint16_t port, uint16_t value) {
    io_outb(io, port, value & 0xFF);
    io_outb(io, port + 1, (value >> 8) & 0xFF);
}

void io_outd(IOSystem* io, uint16_t port, uint32_t value) {
    io_outb(io, port, value & 0xFF);
    io_outb(io, port + 1, (value >> 8) & 0xFF);
    io_outb(io, port + 2, (value >> 16) & 0xFF);
    io_outb(io, port + 3, (value >> 24) & 0xFF);
}

// Manipulação de dispositivos
void io_keyboard_press(IOSystem* io, uint8_t scancode) {
    if (!io) return;
    
    io->keyboard.scancode = scancode;
    io->keyboard.data_available = true;
    
    // Gerar interrupção se habilitada
    if (io->keyboard.interrupt_enabled && io->interrupts_enabled) {
        // TODO: Disparar IRQ_KEYBOARD
    }
}

void io_serial_write(IOSystem* io, uint8_t data) {
    if (!io) return;
    
    io->serial.data = data;
    io->serial.ready = true;
}

int io_serial_read(IOSystem* io) {
    if (!io || !io->serial.ready) return -1;
    
    io->serial.ready = false;
    return io->serial.data;
}

void io_timer_tick(IOSystem* io) {
    if (!io) return;
    
    io->timer.counter++;
    
    // Gerar interrupção se habilitada
    if (io->timer.interrupt_enabled && io->interrupts_enabled) {
        // TODO: Disparar IRQ_TIMER
    }
}

// Interrupções
bool io_check_interrupts(IOSystem* io) {
    if (!io) return false;
    
    // Verificar se há interrupções pendentes
    return (io->keyboard.data_available && io->keyboard.interrupt_enabled) ||
           (io->timer.interrupt_enabled);
}

uint8_t io_get_interrupt_vector(IOSystem* io) {
    if (!io) return 0xFF;
    
    // Prioridade: timer > teclado > serial
    if (io->timer.interrupt_enabled) {
        return IRQ_TIMER;
    }
    if (io->keyboard.data_available && io->keyboard.interrupt_enabled) {
        return IRQ_KEYBOARD;
    }
    
    return 0xFF;  // Nenhuma interrupção
}
