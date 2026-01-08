// lexer.c - Lexer completo e funcional
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

// ==================== ESTRUTURA INTERNA ====================
typedef struct {
    char* source;
    int length;
    int position;
    int line;
    
    Token* tokens;
    int token_count;
    int token_capacity;
    int current_token;
} LexerState;

static LexerState state = {0};

// ==================== FUNÇÕES AUXILIARES ====================
static char peek(void) {
    if (state.position >= state.length) return '\0';
    return state.source[state.position];
}

static char advance(void) {
    if (state.position >= state.length) return '\0';
    
    char c = state.source[state.position++];
    if (c == '\n') state.line++;
    return c;
}

static void skip_whitespace_and_comments(void) {
    while (state.position < state.length) {
        char c = peek();
        
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            advance();
            continue;
        }
        
        if (c == '/') {
            if (state.position + 1 < state.length && 
                state.source[state.position + 1] == '/') {
                // Comentário de linha
                advance(); // /
                advance(); // /
                while (state.position < state.length && peek() != '\n') {
                    advance();
                }
                continue;
            }
            
            if (state.position + 1 < state.length && 
                state.source[state.position + 1] == '*') {
                // Comentário de bloco
                advance(); // /
                advance(); // *
                while (state.position < state.length) {
                    if (peek() == '*' && 
                        state.position + 1 < state.length && 
                        state.source[state.position + 1] == '/') {
                        advance(); // *
                        advance(); // /
                        break;
                    }
                    advance();
                }
                continue;
            }
        }
        
        break;
    }
}

static void add_token(int type, char* text) {
    if (state.token_count >= state.token_capacity) {
        state.token_capacity = state.token_capacity ? state.token_capacity * 2 : 256;
        state.tokens = realloc(state.tokens, state.token_capacity * sizeof(Token));
    }
    
    Token* tok = &state.tokens[state.token_count++];
    tok->type = type;
    tok->line = state.line;
    
    if (text) {
        tok->text = strdup(text);
        
        if (type == 101) { // NUMBER
            tok->int_val = atoll(text);
        } else if (type == 102) { // STRING
            tok->str_val = strdup(text);
        } else if (type == 103) { // CHAR
            tok->char_val = text[0];
        }
    } else {
        tok->text = NULL;
    }
}

// ==================== FUNÇÕES PÚBLICAS ====================
void lexer_init(const char* filename) {
    // Limpar estado anterior
    if (state.source) {
        free(state.source);
        state.source = NULL;
    }
    
    if (state.tokens) {
        for (int i = 0; i < state.token_count; i++) {
            if (state.tokens[i].text) free(state.tokens[i].text);
        }
        free(state.tokens);
        state.tokens = NULL;
    }
    
    // Ler arquivo
    FILE* f = fopen(filename, "rb");
    if (!f) {
        perror("lexer_init");
        exit(1);
    }
    
    fseek(f, 0, SEEK_END);
    state.length = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    state.source = malloc(state.length + 1);
    fread(state.source, 1, state.length, f);
    state.source[state.length] = '\0';
    fclose(f);
    
    // Inicializar estado
    state.position = 0;
    state.line = 1;
    state.tokens = NULL;
    state.token_count = 0;
    state.token_capacity = 0;
    state.current_token = 0;
}

void lex(void) {
    while (state.position < state.length) {
        skip_whitespace_and_comments();
        if (state.position >= state.length) break;
        
        char c = peek();
        int start_pos = state.position;
        
        // Identificadores
        if (isalpha(c) || c == '_') {
            advance();
            while (isalnum(peek()) || peek() == '_') {
                advance();
            }
            
            int len = state.position - start_pos;
            char* ident = malloc(len + 1);
            strncpy(ident, &state.source[start_pos], len);
            ident[len] = '\0';
            
            // Palavras-chave
            if (strcmp(ident, "int") == 0) add_token(201, ident);
            else if (strcmp(ident, "void") == 0) add_token(200, ident);
            else if (strcmp(ident, "return") == 0) add_token(209, ident);
            else if (strcmp(ident, "main") == 0) add_token(100, ident);
            else add_token(100, ident);
            
            free(ident);
            continue;
        }
        
        // Números
        if (isdigit(c)) {
            advance();
            while (isdigit(peek())) {
                advance();
            }
            
            int len = state.position - start_pos;
            char* num = malloc(len + 1);
            strncpy(num, &state.source[start_pos], len);
            num[len] = '\0';
            
            add_token(101, num);
            free(num);
            continue;
        }
        
        // Operadores e pontuação
        advance(); // Consome o caractere atual
        
        switch (c) {
            case '(': add_token(400, "("); break;
            case ')': add_token(401, ")"); break;
            case '{': add_token(402, "{"); break;
            case '}': add_token(403, "}"); break;
            case ';': add_token(406, ";"); break;
            case '=':
                if (peek() == '=') {
                    advance();
                    add_token(313, "==");
                } else {
                    add_token(307, "=");
                }
                break;
            default:
                // Ignorar caracteres desconhecidos
                break;
        }
    }
    
    // Token de EOF
    add_token(0, "EOF");
}

void lexer_cleanup(void) {
    if (state.source) free(state.source);
    state.source = NULL;
    
    if (state.tokens) {
        for (int i = 0; i < state.token_count; i++) {
            if (state.tokens[i].text) free(state.tokens[i].text);
        }
        free(state.tokens);
        state.tokens = NULL;
    }
    
    state.length = state.position = state.token_count = 
    state.token_capacity = state.current_token = 0;
}

int lexer_get_position(void) {
    return state.token_count;
}

void lexer_set_position(int pos) {
    if (pos >= 0 && pos < state.token_count) {
        state.current_token = pos;
    }
}

Token* lexer_current_token(void) {
    if (state.current_token < state.token_count) {
        return &state.tokens[state.current_token];
    }
    return NULL;
}

Token* lexer_peek_token(int offset) {
    int pos = state.current_token + offset;
    if (pos >= 0 && pos < state.token_count) {
        return &state.tokens[pos];
    }
    return NULL;
}

bool lexer_match(int type) {
    Token* tok = lexer_current_token();
    if (tok && tok->type == type) {
        state.current_token++;
        return true;
    }
    return false;
}

Token* lexer_expect(int type) {
    Token* tok = lexer_current_token();
    if (!tok || tok->type != type) {
        fprintf(stderr, "Erro: Token esperado tipo %d\n", type);
        return NULL;
    }
    state.current_token++;
    return tok;
}

bool lexer_is_at_end(void) {
    return state.current_token >= state.token_count || 
           state.tokens[state.current_token].type == 0;
}
