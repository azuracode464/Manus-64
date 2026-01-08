// compiler.c - Coordenador principal
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "compiler.h"
#include "lexer.h"
#include "parser.h"
#include "codegen.h"

static int had_error = 0;
static int had_warning = 0;

void compiler_error(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    fprintf(stderr, "Erro: ");
    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\n");
    va_end(args);
    had_error = 1;
}

void compiler_warning(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    fprintf(stderr, "Aviso: ");
    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\n");
    va_end(args);
    had_warning = 1;
}

// Preprocessador simples
static char* preprocess(const char* source) {
    // Implementação básica:
    // 1. Remove comentários
    // 2. Expande #include
    // 3. Processa #define
    
    char* result = malloc(strlen(source) * 2 + 1);
    const char* p = source;
    char* q = result;
    
    while (*p) {
        // Comentários de linha
        if (*p == '/' && p[1] == '/') {
            while (*p && *p != '\n') p++;
            continue;
        }
        
        // Comentários de bloco
        if (*p == '/' && p[1] == '*') {
            p += 2;
            while (*p && !(*p == '*' && p[1] == '/')) p++;
            if (*p) p += 2;
            continue;
        }
        
        // Diretivas
        if (*p == '#') {
            // Pular diretivas por enquanto
            while (*p && *p != '\n') p++;
            continue;
        }
        
        *q++ = *p++;
    }
    
    *q = '\0';
    return result;
}

// compiler.c - Modifique a função compile_file()

int compile_file(const char* input_file, const char* output_file) {
    printf("=== Compilador C99 Manus-64 ===\n");
    printf("Arquivo de entrada:  %s\n", input_file);
    printf("Arquivo de saída:    %s\n", output_file);
    
    // 1. Ler arquivo
    printf("1. Lendo arquivo fonte...\n");
    FILE* f = fopen(input_file, "r");
    if (!f) {
        printf("ERRO: Não foi possível abrir: %s\n", input_file);
        return 1;
    }
    
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    char* source = malloc(size + 1);
    fread(source, 1, size, f);
    source[size] = '\0';
    fclose(f);
    
    printf("   Tamanho: %ld bytes\n", size);
    
    // Pré-processamento simples
    printf("2. Pré-processamento...\n");
    char* processed = preprocess(source);
    free(source);
    
    // Salvar temporariamente
    FILE* tmp = fopen("__temp.c", "w");
    if (tmp) {
        fwrite(processed, 1, strlen(processed), tmp);
        fclose(tmp);
    }
    
    // Análise léxica
    printf("3. Análise léxica...\n");
    lexer_init("__temp.c");
    lex();
    printf("   Tokens gerados: %d\n", lexer_get_position());
    
    // Inicializar gerador de código
    printf("4. Inicializando gerador de código...\n");
    gen_init();
    
    // Análise sintática
    printf("5. Análise sintática...\n");
    parse_program();
    
    printf("6. Emitindo seção de dados...\n");
    gen_emit_data_section();
    
    printf("7. Escrevendo arquivo binário...\n");
    gen_write_output(output_file);
    
    // Limpeza
    printf("8. Limpando...\n");
    gen_cleanup();
    lexer_cleanup();
    free(processed);
    remove("__temp.c");
    
    printf("\nCompilação concluída com sucesso!\n");
    return 0;
}
