// parser.h - Interface do parser CORRIGIDA
#ifndef PARSER_H
#define PARSER_H

#include <stdbool.h>

// Tipos de dados
typedef enum {
    TYPE_VOID,
    TYPE_INT,
    TYPE_CHAR,
    TYPE_LONG,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_BOOL,
    TYPE_POINTER,
    TYPE_ARRAY,
    TYPE_FUNCTION
} TypeKind;

typedef struct Type {
    TypeKind kind;
    struct Type* base;
    struct Type* return_type;
    int size;
    int array_size;
    int param_count;
    struct Type** params;
} Type;

typedef struct Symbol {
    char* name;
    Type* type;
    int offset;
    int address;
    bool is_function;
    bool is_param;
    bool is_global;
} Symbol;

// Funções públicas
void parse_program(void);
Symbol* find_symbol(const char* name);
void enter_scope(void);
void exit_scope(void);

// Protótipos para funções do parser (agora estão no parser.c)
void parse_expression(void);
void parse_statement(void);

#endif
