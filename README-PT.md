Manus-64 (Português)

https://img.shields.io/badge/Licença-MIT-blue.svg
https://img.shields.io/badge/Linguagem-C-blue.svg
https://img.shields.io/badge/Arquitetura-64--bit-green.svg

Um emulador de processador 64-bit educacional com compilador C99.

Índice

· Visão Geral
· Características
· Começo Rápido
· Arquitetura
· Estrutura do Projeto
· Compilação
· Uso
· Exemplos
· Documentação
· Contribuindo
· Licença

Visão Geral

Manus-64 é um sistema educacional completo para aprendizado de arquitetura de computadores, compiladores e sistemas operacionais. Inclui:

· Emulador: Emulação completa de processador 64-bit
· Compilador C99: Compilador C para a arquitetura Manus-64
· Sistema de Memória: 16MB com proteção
· Sistema de I/O: Emulação de teclado, timer, serial e IDE

Características

Emulador

· Arquitetura RISC-like 64-bit
· 16 registradores de propósito geral
· 45 instruções implementadas
· Sistema de proteção de memória
· Suporte a interrupções de hardware
· Emulação de dispositivos (teclado, timer, serial, IDE)

Compilador

· Subconjunto do C99
· Gera código binário para Manus-64
· Lexer, parser e gerador de código
· Pipeline de compilação simples mas funcional

Começo Rápido

Pré-requisitos

· GCC ou Clang
· Make
· Bibliotecas padrão C

Clonar e Compilar

```bash
# Clonar o repositório
git clone https://github.com/seuusuario/manus-64.git
cd manus-64

# Compilar emulador e compilador
make all

# Ou compilar separadamente
cd emu && make
cd ../cc && make
```

Executar um Programa Simples

```bash
# Compilar um programa C
cd cc
./cc exemplos/ola.c -o ola.bin

# Executar no emulador
cd ../emu
./m64emu ../cc/ola.bin
```

Arquitetura

Registradores do Processador

```
RAX  RBX  RCX  RDX  RSI  RDI  RBP  RSP
R8   R9   R10  R11  R12  R13  R14  R15
RIP  RFLAGS
CS   DS   ES   FS   GS   SS
```

Mapa de Memória

```
0x000000 - 0x0FFFFF:  Código e dados (1MB)
0x100000 - 0x1FFFFF:  Heap (1MB)
0xB8000 - 0xBCFFF:    Buffer VGA texto
0xFFE000 - 0xFFFFFF:  Pilha (~8KB)
Restante:             Memória livre
```

Conjunto de Instruções

· Transferência de Dados: MOV, PUSH, POP
· Aritméticas: ADD, SUB, MUL, DIV
· Lógicas: AND, OR, XOR, NOT
· Controle de Fluxo: JMP, CALL, RET, saltos condicionais
· I/O: IN, OUT
· Sistema: INT, IRET, HLT, SYSCALL

Estrutura do Projeto

```
manus-64/
├── emu/                    # Emulador
│   ├── include/           # Arquivos cabeçalho
│   │   ├── common.h
│   │   ├── cpu.h
│   │   ├── memory.h
│   │   ├── io.h
│   │   └── instructions.h
│   ├── src/               # Arquivos fonte
│   │   ├── cpu.c
│   │   ├── memory.c
│   │   ├── io.c
│   │   ├── instructions.c
│   │   └── emu.c
│   ├── Makefile
│   └── simple.bin         # Exemplo binário
├── cc/                     # Compilador C99
│   ├── main.c
│   ├── compiler.c
│   ├── lexer.c
│   ├── parser.c
│   ├── codegen.c
│   ├── compiler.h
│   ├── lexer.h
│   ├── parser.h
│   ├── codegen.h
│   ├── Makefile
│   └── exemplos/          # Exemplos de programas C
├── docs/                   # Documentação
├── testes/                 # Arquivos de teste
└── Makefile               # Makefile raiz
```

Compilação

Compilação Completa

```bash
make all          # Compilar tudo
make clean        # Limpar artefatos de compilação
```

Apenas Emulador

```bash
cd emu
make              # Compilar emulador
make test         # Executar testes
make clean        # Limpar emulador
```

Apenas Compilador

```bash
cd cc
make              # Compilar compilador
make test         # Executar testes
make clean        # Limpar compilador
```

Uso

Uso do Compilador

```bash
./cc fonte.c -o saida.bin    # Compilar C para binário
./cc fonte.c                  # Cria a.bin por padrão
```

Uso do Emulador

```bash
./m64emu programa.bin           # Executar normalmente
./m64emu programa.bin -s        # Modo passo a passo
./m64emu programa.bin -c 1000   # Executar 1000 ciclos
./m64emu programa.bin -d        # Dump de memória após execução
```

Comandos do Modo Passo a Passo

· Enter: Executar próxima instrução
· r: Mostrar registradores
· q: Sair

Exemplos

Exemplo 1: Retorno Simples

```c
// simples.c
int main() {
    return 42;
}
```

```bash
cd cc
./cc simples.c -o simples.bin
cd ../emu
./m64emu ../cc/simples.bin
```

Exemplo 2: Aritmética

```c
// calculo.c
int main() {
    return (10 + 5) * 2;
}
```

Exemplo 3: I/O Básico (via serial)

```c
// ola.c
int main() {
    // Escrever "Olá" na porta serial
    // Requer assembly inline ou extensões do compilador
    return 0;
}
```

Documentação

Documentação detalhada disponível no diretório docs/:

· DOCS.md: Documentação completa do sistema (Inglês)
· DOCS-PT.md: Documentação completa do sistema (Português)
· API.md: Referência da API de desenvolvimento
· INSTRUCTIONS.md: Referência do conjunto de instruções
· COMPILER.md: Guia de uso do compilador

Contribuindo

Aceitamos contribuições! Veja como ajudar:

1. Fork o repositório
2. Clone seu fork
3. Crie um branch para sua funcionalidade
4. Commit suas alterações
5. Push para seu fork
6. Crie um Pull Request

Diretrizes de Desenvolvimento

· Siga o estilo de código existente
· Adicione testes para novas funcionalidades
· Atualize a documentação
· Mantenha o foco educacional

Áreas Precisando de Ajuda

· Expandir funcionalidades do compilador
· Adicionar mais emulação de dispositivos
· Criar assembler
· Adicionar ferramentas de debug
· Escrever mais exemplos

Licença

Este projeto está licenciado sob a Licença MIT - veja o arquivo LICENSE para detalhes.

Agradecimentos

· Inspirado por projetos educacionais como xv6, NachOS e JOS
· Construído para educação em ciência da computação
· Agradecemos a todos os contribuidores e testadores

Contato

Para dúvidas, sugestões ou contribuições:

· Abra uma Issue
· Envie um Pull Request

---

Manus-64: Aprendendo arquitetura de computadores, uma instrução por vez.
