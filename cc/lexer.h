// lexer.h - Interface do analisador léxico CORRIGIDA
#ifndef LEXER_H
#define LEXER_H

#include <stdbool.h>

// Estrutura do token - usando defines numéricos
typedef struct Token {
    int type;           // Tipo numérico do token
    char* text;
    int line;
    int col;
    union {
        int64_t int_val;
        double float_val;
        char* str_val;
        char char_val;
    };
} Token;

// Funções públicas
void lexer_init(const char* filename);
void lex(void);
void lexer_cleanup(void);

// Controle de tokens
int lexer_get_position(void);
void lexer_set_position(int pos);
Token* lexer_current_token(void);
Token* lexer_peek_token(int offset);
bool lexer_match(int type);
Token* lexer_expect(int type);
bool lexer_is_at_end(void);

#endif
