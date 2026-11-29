#ifndef bf_h
#define bf_h 1

#include "./const.h"

bool detail_is_bf_cmd(char c) {
    return c == '+' || c == '-' || c == '>' || c == '<' || c == '.' || c == ',' || c == '[' || c == ']';
}

bool detail_is_bf_haver(char a, char b) {
    return (a == '+' && b == '-') || (a == '-' && b == '+') || (a == '>' && b == '<') || (a == '<' && b == '>');
}

bool bf_gen_zero_code(char **str, size_t *size) {
    char *code = *str;
    size_t r = 0;
    size_t w = 0;
    size_t level = 0;
    bool useful = false;
    while (code[r]) {
        if (code[r] == '[') level++;
        else if ((code[r] == ']') && level) level--;
        else if ((code[r] == ',') && !level) {
            useful = true;
            code[w++] = ',';
        }
        r++;
    }
    code[w] = 0;
    *size = w;
    return useful;
}

bool bf_optim(char *s) {
    if (!s) return false;
    int64_t r = 0;
    int64_t w = 0;
    bool useful = false;
    for (; s[r]; r++) {
        if (!detail_is_bf_cmd(s[r])) continue;
        if (w && detail_is_bf_haver(s[w - 1], s[r])) w--;
        else {
            if ((s[r] == '.') || (s[r] == ',')) useful = true;
            s[w++] = s[r];
        }
    }
    s[w] = 0;
    bool f = true;
    while (f) {
        f = false;
        r = 0;
        w = 0;
        for (; s[r]; r++) {
            if (strncmp(s + r, "[+]", 3) == 0) {
                f = true;
                s[w++] = '['; s[w++] = '-'; s[w++] = ']';
                r += 2;
            }
            else if (strncmp(s + r, "[[-]]", 5) == 0) {
                f = true;
                s[w++] = '['; s[w++] = '-'; s[w++] = ']';
                r += 4;
            }
            else if (strncmp(s + r, "[-][-]", 6) == 0) {
                f = true;
                s[w++] = '['; s[w++] = '-'; s[w++] = ']';
                r += 5;
            }
            else if ((s[r] == '+') || (s[r] == '-')) {
                size_t r2 = r;
                while ((s[r2] == '+') || (s[r2] == '-')) r2++;
                if (strncmp(s + r2, "[-]", 3) == 0) {
                    f = true;
                    s[w++] = '['; s[w++] = '-'; s[w++] = ']';
                    r = r2 + 2;
                } else {
                    memset(s + w, s[r], r2 - r);
                    w += r2 - r;
                    r = r2 - 1;
                }
            }
            else s[w++] = s[r];
        }
        s[w] = 0;
    }
    return useful;
}

char *detail_bf_gen_move(size_t num) {
    char *str = (char*)callocate(num + 1, 1);
    memset(str, '>', num);
    str[num] = 0;
    return str;
}

char *detail_bf_gen_set(int8_t num) {
    static char buf[256];
    size_t count = num;
    if (num < 0) count = -num;
    memset(buf, (num >= 0) ? '+' : '-', count);
    buf[count] = 0;
    return buf;
}

string_t *bf_pre_run(char **str, size_t *cap, size_t *size, size_t count_cells) {
    string_t *print_buf = string_init();
    uint8_t *memory = (uint8_t*)callocate(count_cells, 1);
    size_t pos = 0;
    char *code = *str;
    size_t r = 0;
    while (code[r] && (code[r] != ',') && (code[r] != '[') && (code[r] != ']')) {
        if (code[r] == '+') memory[pos]++;
        else if (code[r] == '-') memory[pos]--;
        else if (code[r] == '<') pos = (pos - 1) % count_cells;
        else if (code[r] == '>') pos = (pos + 1) % count_cells;
        else if ((code[r] == '.') && memory[pos]) {
            static char buf[8];
            snprintf(buf, sizeof(buf), "\\x%02x", memory[pos]);
            string_append_string(print_buf, buf);
        }
        r++;
    }
    if (code[r] == ']') return print_buf;
    string_t *precode = string_init();
    size_t pos2 = 0;
    for (size_t i = 0; i < count_cells; i++) {
        if (memory[i]) {
            char *s1 = detail_bf_gen_move(i);
            char *s2 = detail_bf_gen_set(memory[i]);
            string_append_memory(precode, s1, i - pos2);
            string_append_string(precode, s2);
            pos2 = i;
            delete(s1);
        }
    }
    *str = (char*)creserve(*str, cap, *size, precode->len, 1);
    memmove(*str + precode->len, *str + r, *size - r);
    memcpy(*str, precode->data, precode->len);
    *size += precode->len;
    return print_buf;
}

typedef struct error_loop_s {
    size_t line;
    size_t column;
    char loop;
} error_loop_t;

typedef struct error_loops_s {
    error_loop_t *loops;
    size_t size;
    size_t cap;
} error_loops_t;

error_loops_t *error_loops_init(void) {
    return (error_loops_t*)callocate(1, sizeof(error_loops_t));
}

void error_loops_free(void *eloops) {
    delete(((error_loops_t*)eloops)->loops);
    delete(eloops);
}

void error_loops_append(error_loops_t *eloops, size_t line, size_t column, char loop) {
    error_loop_t eloop;
    eloop.line = line;
    eloop.column = column;
    eloop.loop = loop;
    eloops->loops = append(eloops->loops, &eloops->cap, &eloops->size, &eloop, sizeof(eloop));
}

void error_loops_pop(error_loops_t *eloops) {
    if (eloops->size) eloops->size--;
}

error_loops_t *bf_check_loops(const char *s) {
    error_loops_t *eloops = error_loops_init();
    if (!s) return eloops;
    size_t line = 1;
    size_t column = 0;
    for (size_t i = 0; s[i]; i++) {
        if (s[i] == '\n') {
            line++;
            column = 0;
        } else column++;
        if (s[i] == '[') error_loops_append(eloops, line, column, '[');
        else if (s[i] == ']') {
            if (!eloops->size) error_loops_append(eloops, line, column, ']');
            else error_loops_pop(eloops);
        }
    }
    return eloops;
}

void bf_append_error_loops(error_loops_t *eloops, char **code, size_t *cap, size_t *size) {
    size_t count_unclosed = 0;
    size_t count_closed = 0;
    for (size_t i = 0; i < eloops->size; i++) {
        if (eloops->loops[i].loop == '[') count_unclosed++;
        else count_closed++;
    }
    *code = (char*)creserve(*code, cap, *size, count_unclosed + count_closed, 1);
    memmove(*code + count_closed, *code, *size);
    memset(*code, '[', count_closed);
    *size += count_closed;
    memset(*code + *size, ']', count_unclosed);
    *size += count_unclosed;
}

#endif
