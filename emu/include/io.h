#ifndef IO_H
#define IO_H

#include "common.h"

typedef struct {
    uint8_t data;
    bool ready;
    bool interrupt_enabled;
} SerialPort;

typedef struct {
    uint8_t scancode;
    bool data_available;
    bool interrupt_enabled;
} Keyboard;

typedef struct {
    uint64_t counter;
    uint32_t divisor;
    bool interrupt_enabled;
} Timer;

typedef struct {
    uint8_t command;
    uint8_t status;
    uint8_t sector_count;
    uint32_t lba;
    uint8_t* buffer;
    size_t buffer_size;
} IDEDevice;

typedef struct {
    // PIC (Programmable Interrupt Controller)
    uint8_t pic_master_command;
    uint8_t pic_master_data;
    uint8_t pic_slave_command;
    uint8_t pic_slave_data;
    uint8_t pic_master_mask;
    uint8_t pic_slave_mask;
    
    // Dispositivos
    SerialPort serial;
    Keyboard keyboard;
    Timer timer;
    IDEDevice ide;
    
    // Portas gerais
    uint8_t ports[65536];
    
    // Estado
    bool interrupts_enabled;
} IOSystem;

// Funções públicas
IOSystem* io_create(void);
void io_destroy(IOSystem* io);
void io_reset(IOSystem* io);

// Operações de I/O
uint8_t io_inb(IOSystem* io, uint16_t port);
uint16_t io_inw(IOSystem* io, uint16_t port);
uint32_t io_ind(IOSystem* io, uint16_t port);

void io_outb(IOSystem* io, uint16_t port, uint8_t value);
void io_outw(IOSystem* io, uint16_t port, uint16_t value);
void io_outd(IOSystem* io, uint16_t port, uint32_t value);

// Manipulação de dispositivos
void io_keyboard_press(IOSystem* io, uint8_t scancode);
void io_serial_write(IOSystem* io, uint8_t data);
int io_serial_read(IOSystem* io);
void io_timer_tick(IOSystem* io);

// Interrupções
bool io_check_interrupts(IOSystem* io);
uint8_t io_get_interrupt_vector(IOSystem* io);

#endif // IO_H
