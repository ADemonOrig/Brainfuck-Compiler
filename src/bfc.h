#ifndef bfc_h
#define bfc_h 1

#include "./const.h"
#include "./bf.h"

typedef enum detail_opcode_s {
    token_opcode_nil = 0,
    token_opcode_op,
    token_opcode_move,
    token_opcode_in,
    token_opcode_get,
    token_opcode_loop,
    token_opcode_set,
    token_opcode_mul
} token_opcode_t;

typedef struct detail_token_s {
    token_opcode_t opcode;
    void *data;
    size_t size;
    uint8_t elsz;
} token_t;

token_t *token_init(void) {
    return (token_t*)callocate(1, sizeof(token_t));
}

void token_free(void *token) {
    delete(((token_t*)token)->data);
    delete(token);
}

void token_append(token_t *token, void *data) {
    token->data = reallocate(token->data, token->size + 1, token->elsz);
    memcpy(token->data + (token->size * token->elsz), data, token->elsz);
    token->size++;
}

token_t *token_clone(token_t *token) {
    token_t *tk = token_init();
    tk->data = allocate(token->size, token->elsz);
    memcpy(tk->data, token->data, token->elsz);
    tk->opcode = token->opcode;
    tk->size = token->size;
    tk->elsz = token->elsz;
    return tk;
}

typedef struct detail_tokens_s {
    token_t **data;
    size_t size;
    size_t cap;
} tokens_t;

tokens_t *tokens_init(void) {
    return (tokens_t*)callocate(1, sizeof(tokens_t));
}

void tokens_free(void *tokens) {
    if (((tokens_t*)tokens)->data) {
        for (size_t i = 0; i < ((tokens_t*)tokens)->size; i++) token_free(((tokens_t*)tokens)->data[i]);
        free(((tokens_t*)tokens)->data);
    }
    free(tokens);
}

void tokens_append(tokens_t *tokens, token_t *token) {
    tokens->data = (token_t**)reserve(tokens->data, &tokens->cap, tokens->size, 1, sizeof(token_t*));
    tokens->data[tokens->size] = token_clone(token);
    tokens->size++;
}

void tokens_pop(tokens_t *tokens) {
    if (tokens->size) {
        tokens->size--;
        token_free(tokens->data[tokens->size]);
    }
}

void tokens_append_at(tokens_t *tokens, token_t *token, size_t index) {
    tokens->data = (token_t**)reserve(tokens->data, &tokens->cap, tokens->size, 1, sizeof(token_t*));
    memmove(tokens->data + index + 1, tokens->data + index, (tokens->size - index) * sizeof(token_t*));
    tokens->data[index] = token_clone(token);
    tokens->size++;
}

void tokens_pop_at(tokens_t *tokens, size_t index) {
    if (tokens->size) {
        token_free(tokens->data[index]);
        memmove(tokens->data + index, tokens->data + index + 1, (tokens->size - index - 1) * sizeof(token_t*));
        tokens->size++;
    }
}

typedef enum detail_language_e {
    lang_bf,
    lang_asm,
    lang_c,
    lang_cpp,
    lang_rust,
    lang_python,
    lang_ruby,
    lang_shell
} lang_t;

typedef struct detail_bfc_s {
    string_t *result;
    string_t *code;
    tokens_t *tokens;
    lang_t lang;
    size_t count_cells;
    uint8_t level_optim;
    bool verbose;
} bfc_t;

bfc_t *bfc_init(void) {
    bfc_t *bfc = (bfc_t*)allocate(1, sizeof(bfc_t));
    bfc->result = string_init();
    bfc->code = string_init();
    bfc->tokens = tokens_init();
    bfc->lang = lang_bf;
    bfc->count_cells = 0;
    bfc->level_optim = 0;
    bfc->verbose = false;
    return bfc;
}

void bfc_free(void *bfc) {
    string_free(((bfc_t*)bfc)->result);
    string_free(((bfc_t*)bfc)->code);
    tokens_free(((bfc_t*)bfc)->tokens);
    free(bfc);
}

void bfc_compile(bfc_t *bfc) {
    string_append_memory(bfc->result, bfc->code->data, bfc->code->len);
}

#endif
