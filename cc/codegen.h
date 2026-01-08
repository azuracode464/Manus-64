// codegen.h - Interface do gerador de código (ATUALIZADO)
#ifndef CODEGEN_H
#define CODEGEN_H

#include "parser.h"

// Inicialização
void gen_init(void);
void gen_cleanup(void);

// Controle de fluxo
int gen_label(void);
void gen_label_def(int label);
void gen_jump(int label);
void gen_conditional_jump(int label, int condition);
void gen_break(void);
void gen_continue(void);

// Funções
void gen_function_prologue(const char* name);
void gen_function_epilogue(void);
void gen_function_call(const char* name, int arg_count);
void gen_return(void);

// Expressões
void gen_load_immediate(int64_t value);
void gen_load_string(const char* str);
void gen_load_variable(Symbol* sym);
void gen_store_variable(Symbol* sym);
void gen_dereference(void);

// Operações
void gen_binary_operation(int op);
void gen_compare_operation(int op);  // ADICIONADO
void gen_negate(void);
void gen_logical_not(void);
void gen_bitwise_not(void);
void gen_pre_inc_dec(int is_inc);
void gen_post_inc_dec(int is_inc);
void gen_array_subscript(void);
void gen_member_access(void);
void gen_pop_expression(void);

// Novas funções
void gen_emit_data_section(void);
void gen_address_of(void);
void gen_assignment(int op);
void gen_ternary_combine(void);
void gen_cast(Type* type);
void gen_switch_start(void);
void gen_switch_end(void);
void gen_case_label(int label);
void gen_goto(const char* label);
void gen_unary_operation(int op);

// Saída
void gen_write_output(const char* filename);

#endif
