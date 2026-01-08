// main.c - Ponto de entrada corrigido
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compiler.h"

int main(int argc, char** argv) {
    char* input_file = NULL;
    char* output_file = NULL;
    
    // Parse simples de argumentos
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            output_file = argv[++i];
        }
        else if (argv[i][0] == '-') {
            // Ignorar outras opções por enquanto
            printf("Aviso: Opção '%s' ignorada\n", argv[i]);
        }
        else {
            input_file = argv[i];
        }
    }
    
    if (!input_file) {
        printf("Compilador C99 para Manus-64\n");
        printf("Uso: %s <arquivo.c> [-o <saida.bin>]\n", argv[0]);
        printf("Exemplo: %s programa.c -o programa.bin\n", argv[0]);
        printf("         %s programa.c  (gera a.bin)\n", argv[0]);
        return 1;
    }
    
    if (!output_file) {
        output_file = "a.bin";
    }
    
    // Verificar extensão
    if (strstr(input_file, ".c") == NULL && strstr(input_file, ".C") == NULL) {
        printf("Aviso: Arquivo de entrada deve ter extensão .c\n");
    }
    
    return compile_file(input_file, output_file);
}
