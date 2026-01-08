Manus-64: Documentação Concisa

Visão Geral

Processador 64-bit educacional com emulador e compilador C99.

Arquitetura

· 16 registradores (RAX-R15, RIP, RFLAGS)
· Memória: 16MB com proteção
· 45 instruções RISC-like
· I/O mapeado: teclado, timer, serial, IDE
· Interrupções: 16 exceções + 4 IRQs

Instruções Principais

```asm
MOV RAX, 42        # Imediato para registro
ADD RAX, RBX       # Soma
JMP 0x1000         # Salto
CALL func          # Chamada
RET                # Retorno
PUSH RAX           # Empilha
POP RBX            # Desempilha
OUTB 0x3F8, AL     # Saída
INB AL, 0x60       # Entrada
INT 0x20           # Interrupção
```

Layout de Memória

· 0x000000: Código/dados
· 0x100000: Heap
· 0xB8000: VGA (80x25 texto)
· 0x0FFE000: Pilha
· Restante: Livre

Portas de I/O

· 0x60: Teclado
· 0x40: Timer
· 0x3F8: Serial
· 0x1F0: IDE

Compilador C99

Uso

```bash
cc programa.c -o programa.bin
```

Suportado

· Funções main()
· Tipo int
· Expressões aritméticas
· Controle de fluxo básico
· Constantes numéricas

Estrutura

```
cc/
├── main.c          # Ponto de entrada
├── compiler.c      # Coordenador
├── lexer.c         # Análise léxica
├── parser.c        # Análise sintática
└── codegen.c       # Geração código Manus-64
```

Exemplo de Código

```c
int main() {
    return 42;
}
```

Emulador

Uso

```bash
m64emu programa.bin
m64emu programa.bin -s    # Passo a passo
m64emu programa.bin -c 1000  # Executa 1000 ciclos
```

Modos

· Execução normal: Executa até HLT
· Passo a passo: Instrução por instrução
· Debug: Mostra registradores

Comandos (modo passo)

· Enter: Próxima instrução
· r: Mostra registradores
· q: Sai

Compilação

Emulador

```bash
cd emu
make        # Compila
make clean  # Limpa
make test   # Testa
```

Compilador

```bash
cd cc
make        # Compila compilador
./cc programa.c -o programa.bin
```

Exemplo Completo

1. Escreva código C (teste.c):

```c
int main() {
    return 7 + 3;
}
```

1. Compile:

```bash
cd cc
make
./cc teste.c -o teste.bin
```

1. Execute:

```bash
cd emu
make
./m64emu ../cc/teste.bin
```

API de Desenvolvimento

CPU

```c
Manus64* cpu = cpu_create();
cpu_init(cpu);
cpu_run(cpu, 1000);
cpu_dump_registers(cpu);
```

Memória

```c
MemorySystem* mem = memory_create(16*1024*1024);
memory_write64(mem, 0x1000, 0x1234);
uint64_t val = memory_read64(mem, 0x1000);
```

I/O

```c
IOSystem* io = io_create();
io_outb(io, 0x3F8, 'A');  // Envia caractere
uint8_t data = io_inb(io, 0x60);  // Lê teclado
```

Limitações Conhecidas

Emulador

· Timer básico (não preciso)
· IDE simplificado (1 setor)
· Sem MMU/ paginação

Compilador

· Apenas tipo int
· Sem ponto flutuante
· Sem struct/union
· Sem biblioteca padrão

Próximos Passos

1. Expansão do Compilador:
   · Suporte a mais tipos
   · Arrays e ponteiros
   · Chamadas de função
2. Melhorias no Emulador:
   · Timer mais preciso
   · Mais dispositivos
   · Modo protegido
3. Ferramentas:
   · Depurador
   · Assembler
   · Linker

Referência Rápida

Registradores

· RAX: Retorno/acumulador
· RBX: Base
· RCX: Contador
· RDX: Dados
· RSI/RDI: Índices
· RBP: Base pilha
· RSP: Topo pilha
· R8-R15: Gerais extras

Flags

· ZF: Zero (resultado zero)
· SF: Sinal (bit mais alto)
· CF: Carry (overflow unsigned)
· IF: Interrupções habilitadas

Instruções Comuns

· HLT: Para execução
· NOP: Não opera
· CMP A,B: Compara (A-B)
· TEST A,B: AND sem armazenar
· LEA A,B: Calcula endereço

Valores Iniciais

· RIP: 0x1000
· RSP: 0xFFE000
· CS: 0x08
· DS/ES/FS/GS/SS: 0x10

---

Manus-64 - Projeto educacional para aprendizado de arquitetura de computadores e sistemas.
