// codegen.c - Gerador de código completo para Manus-64 (CORRIGIDO)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "compiler.h"
#include "parser.h"
#include "codegen.h"

// ==================== ESTRUTURAS INTERNAS ====================
typedef struct {
    uint8_t* code;
    int size;
    int capacity;
    
    uint8_t* data;
    int data_size;
    int data_capacity;
    
    // Labels para forward references
    struct {
        char* name;
        int addr;
        int ref_count;
        int* ref_locations;
    } *labels;
    int label_count;
    int label_capacity;
    
    // Strings constantes
    struct {
        char* str;
        int addr;
    } *strings;
    int string_count;
    int string_capacity;
    
    // Controle de escopo
    int current_offset;  // Para variáveis locais
    int param_offset;    // Para parâmetros
    
    // Função atual
    Symbol* current_func;
} CodeGenerator;

static CodeGenerator gen = {0};

// ==================== FUNÇÕES AUXILIARES ====================
static void emit_byte(uint8_t byte) {
    if (gen.size >= gen.capacity) {
        gen.capacity = gen.capacity ? gen.capacity * 2 : 4096;
        gen.code = realloc(gen.code, gen.capacity);
    }
    gen.code[gen.size++] = byte;
}

static void emit_qword(uint64_t value) {
    // Little-endian
    for (int i = 0; i < 8; i++) {
        emit_byte((value >> (i * 8)) & 0xFF);
    }
}

static void emit_string(const char* str) {
    size_t str_len = strlen(str);
    if ((size_t)gen.data_size + str_len + 1 > (size_t)gen.data_capacity) {
        gen.data_capacity = gen.data_capacity ? gen.data_capacity * 2 : 4096;
        gen.data = realloc(gen.data, gen.data_capacity);
    }
    
    int addr = gen.data_size;
    strcpy((char*)gen.data + addr, str);
    gen.data_size += (int)str_len + 1;
    
    // Adicionar à tabela de strings
    if (gen.string_count >= gen.string_capacity) {
        gen.string_capacity = gen.string_capacity ? gen.string_capacity * 2 : 16;
        gen.strings = realloc(gen.strings, gen.string_capacity * sizeof(*gen.strings));
    }
    
    gen.strings[gen.string_count].str = strdup(str);
    gen.strings[gen.string_count].addr = addr;
    gen.string_count++;
}

static int find_string(const char* str) {
    for (int i = 0; i < gen.string_count; i++) {
        if (strcmp(gen.strings[i].str, str) == 0) {
            return gen.strings[i].addr;
        }
    }
    return -1;
}

static int add_label(const char* name) {
    if (gen.label_count >= gen.label_capacity) {
        gen.label_capacity = gen.label_capacity ? gen.label_capacity * 2 : 16;
        gen.labels = realloc(gen.labels, gen.label_capacity * sizeof(*gen.labels));
    }
    
    gen.labels[gen.label_count].name = strdup(name);
    gen.labels[gen.label_count].addr = -1;  // Não definido ainda
    gen.labels[gen.label_count].ref_count = 0;
    gen.labels[gen.label_count].ref_locations = NULL;
    
    return gen.label_count++;
}

static int find_label(const char* name) {
    for (int i = 0; i < gen.label_count; i++) {
        if (gen.labels[i].name && strcmp(gen.labels[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

static void add_label_ref(int label_id, int location) {
    if (label_id < 0 || label_id >= gen.label_count) return;
    
    gen.labels[label_id].ref_count++;
    gen.labels[label_id].ref_locations = realloc(gen.labels[label_id].ref_locations,
                                               gen.labels[label_id].ref_count * sizeof(int));
    gen.labels[label_id].ref_locations[gen.labels[label_id].ref_count - 1] = location;
}

// ==================== INICIALIZAÇÃO E LIMPEZA ====================
void gen_init(void) {
    // Inicializar estrutura
    memset(&gen, 0, sizeof(gen));
    
    gen.capacity = 8192;
    gen.code = malloc(gen.capacity);
    
    gen.data_capacity = 4096;
    gen.data = malloc(gen.data_capacity);
    
    gen.label_capacity = 16;
    gen.labels = malloc(gen.label_capacity * sizeof(*gen.labels));
    
    gen.string_capacity = 16;
    gen.strings = malloc(gen.string_capacity * sizeof(*gen.strings));
    
    // Inicialização padrão da CPU
    // mov rsp, 0x0FFE000 (stack dentro de 16MB)
    emit_byte(OP_MOV_REG_IMM);
    emit_byte(REG_RSP);
    emit_qword(0x0FFE000);
}

void gen_cleanup(void) {
    if (gen.code) free(gen.code);
    if (gen.data) free(gen.data);
    
    for (int i = 0; i < gen.label_count; i++) {
        if (gen.labels[i].name) free(gen.labels[i].name);
        if (gen.labels[i].ref_locations) free(gen.labels[i].ref_locations);
    }
    if (gen.labels) free(gen.labels);
    
    for (int i = 0; i < gen.string_count; i++) {
        if (gen.strings[i].str) free(gen.strings[i].str);
    }
    if (gen.strings) free(gen.strings);
    
    memset(&gen, 0, sizeof(gen));
}

// ==================== CONTROLE DE FLUXO ====================
int gen_label(void) {
    static int next_label = 1;
    char name[32];
    snprintf(name, sizeof(name), ".L%d", next_label++);
    return add_label(name);
}

void gen_label_def(int label_id) {
    if (label_id >= 0 && label_id < gen.label_count) {
        gen.labels[label_id].addr = gen.size;
        
        // Resolver referências
        for (int i = 0; i < gen.labels[label_id].ref_count; i++) {
            int ref_loc = gen.labels[label_id].ref_locations[i];
            int32_t offset = gen.size - (ref_loc + 8);
            
            uint8_t* patch_loc = gen.code + ref_loc;
            for (int j = 0; j < 8; j++) {
                patch_loc[j] = (offset >> (j * 8)) & 0xFF;
            }
        }
    }
}

void gen_jump(int label_id) {
    emit_byte(OP_JMP);
    int patch_loc = gen.size;
    emit_qword(0);  // Placeholder
    
    add_label_ref(label_id, patch_loc);
}

void gen_conditional_jump(int label_id, int condition) {
    switch (condition) {
        case 0: emit_byte(OP_JZ); break;   // jump if zero
        case 1: emit_byte(OP_JNZ); break;  // jump if not zero
        case 2: emit_byte(OP_JE); break;   // jump if equal
        case 3: emit_byte(OP_JNE); break;  // jump if not equal
        case 4: emit_byte(OP_JG); break;   // jump if greater
        case 5: emit_byte(OP_JL); break;   // jump if less
        default: emit_byte(OP_JMP); break;
    }
    
    int patch_loc = gen.size;
    emit_qword(0);  // Placeholder
    
    add_label_ref(label_id, patch_loc);
}

// ==================== FUNÇÕES ====================
void gen_function_prologue(const char* name) {
    // Definir label da função
    int label_id = add_label(name);
    gen_label_def(label_id);
    
    // Prologue: push rbp; mov rbp, rsp
    emit_byte(OP_PUSH);
    emit_byte(REG_RBP);
    
    emit_byte(OP_MOV_REG_REG);
    emit_byte(REG_RBP);
    emit_byte(REG_RSP);
    
    // Inicializar offset para variáveis locais
    gen.current_offset = -8;  // Primeira variável local em [rbp-8]
    gen.param_offset = 16;    // Primeiro parâmetro em [rbp+16]
}

void gen_function_epilogue(void) {
    // Epilogue: mov rsp, rbp; pop rbp
    emit_byte(OP_MOV_REG_REG);
    emit_byte(REG_RSP);
    emit_byte(REG_RBP);
    
    emit_byte(OP_POP);
    emit_byte(REG_RBP);
}

void gen_function_call(const char* name, int arg_count) {
    // Salvar registradores caller-saved
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
    
    // Chamar função
    emit_byte(OP_CALL);
    int patch_loc = gen.size;
    emit_qword(0);  // Placeholder para endereço
    
    // Referência forward para label da função
    int label_id = find_label(name);
    if (label_id == -1) {
        label_id = add_label(name);
    }
    add_label_ref(label_id, patch_loc);
    
    // Restaurar registradores
    emit_byte(OP_POP);
    emit_byte(REG_RAX);
    
    // Ajustar pilha para argumentos
    if (arg_count > 0) {
        emit_byte(OP_MOV_REG_IMM);
        emit_byte(REG_RBX);
        emit_qword(arg_count * 8);
        
        emit_byte(OP_ADD);
        emit_byte(REG_RSP);
        emit_byte(REG_RBX);
    }
}

void gen_return(void) {
    // Valor de retorno já está em RAX
    gen_function_epilogue();
    emit_byte(OP_RET);
}

// ==================== EXPRESSÕES ====================
void gen_load_immediate(int64_t value) {
    emit_byte(OP_MOV_REG_IMM);
    emit_byte(REG_RAX);
    emit_qword(value);
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_load_string(const char* str) {
    // Adicionar string à seção de dados
    int str_addr = find_string(str);
    if (str_addr == -1) {
        emit_string(str);
        str_addr = find_string(str);
    }
    
    // Carregar endereço da string
    emit_byte(OP_MOV_REG_IMM);
    emit_byte(REG_RAX);
    emit_qword(0x2000 + str_addr);  // Strings começam em 0x2000
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_load_variable(Symbol* sym) {
    if (!sym) return;
    
    // Implementação simplificada
    emit_byte(OP_MOV_REG_IMM);
    emit_byte(REG_RAX);
    emit_qword(0);  // Endereço 0 para todas as variáveis
    
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_store_variable(Symbol* sym) {
    if (!sym) return;
    
    // Pop valor
    emit_byte(OP_POP);
    emit_byte(REG_RAX);
    
    // Store simplificado
    emit_byte(OP_MOV_REG_IMM);
    emit_byte(REG_RBX);
    emit_qword(0);  // Endereço 0
    
    emit_byte(OP_MOV_MEM_REG);
    emit_byte(REG_RBX);
    emit_byte(REG_RAX);
}

// ==================== OPERAÇÕES ====================
void gen_compare_operation(int op) {
    // Pop operandos
    emit_byte(OP_POP);
    emit_byte(REG_RBX);  // right
    emit_byte(OP_POP);
    emit_byte(REG_RAX);  // left
    
    emit_byte(OP_CMP);
    emit_byte(REG_RAX);
    emit_byte(REG_RBX);
    
    // Setar RAX baseado na comparação
    emit_byte(OP_MOV_REG_IMM);
    emit_byte(REG_RAX);
    emit_qword(1);  // true
    
    int true_label = gen_label();
    int end_label = gen_label();
    
    switch (op) {
        case 6:  // EQ (==)
            emit_byte(OP_JE);
            break;
        case 7:  // NEQ (!=)
            emit_byte(OP_JNE);
            break;
        case 8:  // LT (<)
            emit_byte(OP_JL);
            break;
        case 9:  // GT (>)
            emit_byte(OP_JG);
            break;
        case 10: // LE (<=)
            // a <= b  =>  not (a > b)
            emit_byte(OP_JG);
            break;
        case 11: // GE (>=)
            // a >= b  =>  not (a < b)
            emit_byte(OP_JL);
            break;
        case 15: // AND (&&)
            // Testar ambos
            emit_byte(OP_CMP);
            emit_byte(REG_RAX);
            emit_qword(0);
            emit_byte(OP_JE);
            emit_byte(OP_CMP);
            emit_byte(REG_RBX);
            emit_qword(0);
            emit_byte(OP_JE);
            break;
        case 16: // OR (||)
            emit_byte(OP_CMP);
            emit_byte(REG_RAX);
            emit_qword(0);
            emit_byte(OP_JNE);
            emit_byte(OP_CMP);
            emit_byte(REG_RBX);
            emit_qword(0);
            emit_byte(OP_JNE);
            break;
        default:
            emit_byte(OP_JMP);
            break;
    }
    
    // Jump para patch location
    int patch_loc = gen.size;
    emit_qword(0);
    add_label_ref(true_label, patch_loc);
    
    // False (0)
    emit_byte(OP_MOV_REG_IMM);
    emit_byte(REG_RAX);
    emit_qword(0);
    
    // Jump para fim
    emit_byte(OP_JMP);
    patch_loc = gen.size;
    emit_qword(0);
    add_label_ref(end_label, patch_loc);
    
    // True label
    gen_label_def(true_label);
    emit_byte(OP_MOV_REG_IMM);
    emit_byte(REG_RAX);
    emit_qword(1);
    
    // End label
    gen_label_def(end_label);
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_binary_operation(int op) {
    // Pop operandos
    emit_byte(OP_POP);
    emit_byte(REG_RBX);  // right
    emit_byte(OP_POP);
    emit_byte(REG_RAX);  // left
    
    switch (op) {
        case 1:  // PLUS (+)
            emit_byte(OP_ADD);
            emit_byte(REG_RAX);
            emit_byte(REG_RBX);
            break;
            
        case 2:  // MINUS (-)
            emit_byte(OP_SUB);
            emit_byte(REG_RAX);
            emit_byte(REG_RBX);
            break;
            
        case 3:  // STAR (*)
            emit_byte(OP_MUL);
            emit_byte(REG_RAX);
            emit_byte(REG_RBX);
            break;
            
        case 4:  // SLASH (/)
            emit_byte(OP_DIV);
            emit_byte(REG_RAX);
            emit_byte(REG_RBX);
            break;
            
        case 5:  // PERCENT (%)
            // Modulo simplificado
            // a % b = a - (a/b)*b
            emit_byte(OP_MOV_REG_REG);
            emit_byte(REG_RCX);
            emit_byte(REG_RAX);
            
            emit_byte(OP_DIV);
            emit_byte(REG_RAX);
            emit_byte(REG_RBX);
            
            emit_byte(OP_MUL);
            emit_byte(REG_RAX);
            emit_byte(REG_RBX);
            
            emit_byte(OP_MOV_REG_REG);
            emit_byte(REG_RBX);
            emit_byte(REG_RAX);
            emit_byte(OP_MOV_REG_REG);
            emit_byte(REG_RAX);
            emit_byte(REG_RCX);
            
            emit_byte(OP_SUB);
            emit_byte(REG_RAX);
            emit_byte(REG_RBX);
            break;
            
        case 12: // BIT_AND (&)
            emit_byte(OP_AND);
            emit_byte(REG_RAX);
            emit_byte(REG_RBX);
            break;
            
        case 13: // BIT_OR (|)
            emit_byte(OP_OR);
            emit_byte(REG_RAX);
            emit_byte(REG_RBX);
            break;
            
        case 14: // BIT_XOR (^)
            emit_byte(OP_XOR);
            emit_byte(REG_RAX);
            emit_byte(REG_RBX);
            break;
            
        case 6: case 7: case 8: case 9: case 10: case 11: // Comparações
        case 15: case 16: // Lógicos
            // Estes são tratados por gen_compare_operation
            // Mas precisamos empilhar os operandos de volta
            emit_byte(OP_PUSH);
            emit_byte(REG_RAX);
            emit_byte(OP_PUSH);
            emit_byte(REG_RBX);
            gen_compare_operation(op);
            return;
            
        default:
            // Fallback para ADD
            emit_byte(OP_ADD);
            emit_byte(REG_RAX);
            emit_byte(REG_RBX);
            break;
    }
    
    // Push resultado
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_negate(void) {
    emit_byte(OP_POP);
    emit_byte(REG_RAX);
    emit_byte(OP_NEG);
    emit_byte(REG_RAX);
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_logical_not(void) {
    emit_byte(OP_POP);
    emit_byte(REG_RAX);
    
    // Comparar com zero
    emit_byte(OP_CMP);
    emit_byte(REG_RAX);
    emit_qword(0);
    
    // Setar baseado no resultado
    int true_label = gen_label();
    int end_label = gen_label();
    
    // Se zero, então NOT zero = true (1)
    emit_byte(OP_JZ);
    int patch_loc = gen.size;
    emit_qword(0);
    add_label_ref(true_label, patch_loc);
    
    // False (0)
    emit_byte(OP_MOV_REG_IMM);
    emit_byte(REG_RAX);
    emit_qword(0);
    
    emit_byte(OP_JMP);
    patch_loc = gen.size;
    emit_qword(0);
    add_label_ref(end_label, patch_loc);
    
    // True (1)
    gen_label_def(true_label);
    emit_byte(OP_MOV_REG_IMM);
    emit_byte(REG_RAX);
    emit_qword(1);
    
    // End
    gen_label_def(end_label);
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_bitwise_not(void) {
    emit_byte(OP_POP);
    emit_byte(REG_RAX);
    emit_byte(OP_NOT);
    emit_byte(REG_RAX);
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_pre_inc_dec(int is_inc) {
    emit_byte(OP_POP);
    emit_byte(REG_RAX);
    
    if (is_inc) {
        emit_byte(OP_INC);
        emit_byte(REG_RAX);
    } else {
        emit_byte(OP_DEC);
        emit_byte(REG_RAX);
    }
    
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_post_inc_dec(int is_inc) {
    // Valor original na pilha
    emit_byte(OP_POP);
    emit_byte(REG_RAX);
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);  // Push valor original
    
    if (is_inc) {
        emit_byte(OP_INC);
        emit_byte(REG_RAX);
    } else {
        emit_byte(OP_DEC);
        emit_byte(REG_RAX);
    }
}

// ==================== UTILITÁRIOS ====================
void gen_dereference(void) {
    // Pop ponteiro
    emit_byte(OP_POP);
    emit_byte(REG_RAX);
    
    // Carregar [rax]
    emit_byte(OP_MOV_REG_MEM);
    emit_byte(REG_RAX);
    emit_qword(0);
    
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_address_of(void) {
    // Mantém o endereço na pilha (simplificado)
}

void gen_assignment(int op) {
    // Para simplificar, tratamos apenas = (op 6 baseado em compiler.h)
    if (op == 6) {  // TOK_EQ do compiler.h (assign)
        // Valor em topo, endereço abaixo
        emit_byte(OP_POP);
        emit_byte(REG_RBX);  // valor
        emit_byte(OP_POP);
        emit_byte(REG_RAX);  // endereço
        
        emit_byte(OP_MOV_MEM_REG);
        emit_byte(REG_RAX);
        emit_byte(REG_RBX);
        
        // Push valor de volta
        emit_byte(OP_PUSH);
        emit_byte(REG_RBX);
    } else {
        // Atribuição composta (op é o operador base)
        int base_op = op - 10;  // += vira +, etc
        if (base_op >= 1 && base_op <= 5) {
            gen_binary_operation(base_op);
        }
    }
}

void gen_array_subscript(void) {
    // índice no topo, base abaixo
    emit_byte(OP_POP);
    emit_byte(REG_RBX);  // índice
    emit_byte(OP_POP);
    emit_byte(REG_RAX);  // base
    
    // Calcular offset: base + índice * 8
    emit_byte(OP_MOV_REG_IMM);
    emit_byte(REG_RCX);
    emit_qword(8);
    
    emit_byte(OP_MUL);
    emit_byte(REG_RBX);
    emit_byte(REG_RCX);
    
    emit_byte(OP_ADD);
    emit_byte(REG_RAX);
    emit_byte(REG_RBX);
    
    // Carregar valor
    emit_byte(OP_MOV_REG_MEM);
    emit_byte(REG_RAX);
    emit_qword(0);
    
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_member_access(void) {
    // Simplificado: mesmo que array subscript
    gen_array_subscript();
}

void gen_pop_expression(void) {
    // Descartar valor do topo da pilha
    emit_byte(OP_ADD);
    emit_byte(REG_RSP);
    emit_qword(8);
}

// ==================== OUTPUT ====================
void gen_write_output(const char* filename) {
    FILE* f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Erro ao criar arquivo %s\n", filename);
        return;
    }
    
    // Escrever código
    fwrite(gen.code, 1, gen.size, f);
    
    fclose(f);
    
    // Debug: mostrar estatísticas
    printf("Código gerado: %d bytes\n", gen.size);
    printf("Dados: %d bytes\n", gen.data_size);
    
    // Debug: hex dump
    printf("Hex dump (primeiros 64 bytes):\n");
    for (int i = 0; i < 64 && i < gen.size; i++) {
        printf("%02x ", gen.code[i]);
        if ((i + 1) % 16 == 0) printf("\n");
    }
    printf("\n");
}

void gen_emit_data_section(void) {
    printf("Seção de dados: %d strings constantes\n", gen.string_count);
}

// ==================== FUNÇÕES STUB ====================
void gen_break(void) {
    emit_byte(OP_JMP);
    emit_qword(0);  // Será patchado pelo loop
}

void gen_continue(void) {
    emit_byte(OP_JMP);
    emit_qword(0);
}

void gen_ternary_combine(void) {
    // Combina resultados de ?:
    emit_byte(OP_POP);
    emit_byte(REG_RBX);  // false
    emit_byte(OP_POP);
    emit_byte(REG_RAX);  // true
    emit_byte(OP_PUSH);
    emit_byte(REG_RAX);
}

void gen_cast(Type* type) {
    (void)type;
    // Cast não faz nada
}

void gen_switch_start(void) {
    // Inicialização de switch
}

void gen_switch_end(void) {
    // Finalização de switch
}

void gen_case_label(int label) {
    gen_label_def(label);
}

void gen_goto(const char* label) {
    int label_id = find_label(label);
    if (label_id == -1) {
        label_id = add_label(label);
    }
    gen_jump(label_id);
}

void gen_unary_operation(int op) {
    switch (op) {
        case 2:  // MINUS
            gen_negate();
            break;
        case 17: // NOT
            gen_logical_not();
            break;
        case 18: // BIT_NOT
            gen_bitwise_not();
            break;
        default:
            break;
    }
}
