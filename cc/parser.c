// parser.c - Parser funcional e robusto
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compiler.h"
#include "lexer.h"
#include "parser.h"
#include "codegen.h"

// ==================== FUNÇÕES DO PARSER ====================
void parse_program(void) {
    // Parse: int main() { return <number>; }
    
    // Expect 'int'
    if (!lexer_match(201)) { // INT
        fprintf(stderr, "Erro: Esperado 'int'\n");
        return;
    }
    
    // Expect 'main'
    Token* main_tok = lexer_current_token();
    if (!main_tok || main_tok->type != 100 || 
        (main_tok->text && strcmp(main_tok->text, "main") != 0)) {
        fprintf(stderr, "Erro: Esperado 'main'\n");
        return;
    }
    lexer_match(100); // Consume 'main'
    
    // Expect '('
    if (!lexer_match(400)) { // '('
        fprintf(stderr, "Erro: Esperado '('\n");
        return;
    }
    
    // Expect ')'
    if (!lexer_match(401)) { // ')'
        fprintf(stderr, "Erro: Esperado ')'\n");
        return;
    }
    
    // Expect '{'
    if (!lexer_match(402)) { // '{'
        fprintf(stderr, "Erro: Esperado '{'\n");
        return;
    }
    
    // Generate function prologue
    gen_function_prologue("main");
    
    // Expect 'return'
    if (!lexer_match(209)) { // RETURN
        fprintf(stderr, "Erro: Esperado 'return'\n");
        return;
    }
    
    // Expect number
    Token* num_tok = lexer_current_token();
    if (!num_tok || num_tok->type != 101) { // NUMBER
        fprintf(stderr, "Erro: Esperado número\n");
        return;
    }
    
    // Generate code for number
    gen_load_immediate(num_tok->int_val);
    lexer_match(101); // Consume number
    
    // Expect ';'
    if (!lexer_match(406)) { // ';'
        fprintf(stderr, "Erro: Esperado ';'\n");
        return;
    }
    
    // Generate return
    gen_return();
    
    // Expect '}'
    if (!lexer_match(403)) { // '}'
        fprintf(stderr, "Erro: Esperado '}'\n");
        return;
    }
    
    // Generate function epilogue
    gen_function_epilogue();
}

// Stub functions
Symbol* find_symbol(const char* name) { (void)name; return NULL; }
void enter_scope(void) {}
void exit_scope(void) {}
void parse_expression(void) {}
void parse_statement(void) {}
