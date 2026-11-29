#ifndef string_h
#define string_h 1

#include "./common.h"
#include "./error.h"
#include "./allocate.h"

char *detail_strdup(const char *str) {
    if (!str) return 0;
    size_t len = strlen(str);
    char *dup = (char*)allocate(len + 1, 1);
    memcpy(dup, str, len);
    dup[len] = 0;
    return dup;
}

int64_t detail_string_to_int64(char *str) {
    int64_t num = strtoll(str, 0, 0);
    // if (end == str) return 0;
    return num;
}

char *detail_int64_to_cstring(long long num) {
    static char buf[32];
    snprintf(buf, sizeof(buf), "%lld", num);
    return buf;
}

typedef struct detail_string_s {
    char *data;
    size_t len;
    size_t cap;
} string_t;

string_t *string_init(void) {
    string_t *str = (string_t*)callocate(1, sizeof(string_t));
    str->data = (char*)creserve(str->data, &str->cap, str->len, 1, 1);
    return str;
}

void string_free(string_t *str) {
    delete(str->data);
    free(str);
}

void string_append_char(string_t *str, char c) {
    str->data = (char*)creserve(str->data, &str->cap, str->len, 1, 1);
    str->data[str->len] = c;
    str->len++;
    str->data[str->len] = 0;
}

void string_append_memory(string_t *str, const void *data, size_t n) {
    if (!data) return;
    str->data = (char*)creserve(str->data, &str->cap, str->len, n, 1);
    memmove(str->data + str->len, data, n);
    str->len += n;
    str->data[str->len] = 0;
}

void string_append_string(string_t *str, const char *s) {
    if (!s) return;
    size_t len = strlen(s);
    str->data = (char*)creserve(str->data, &str->cap, str->len, len, 1);
    memmove(str->data + str->len, s, len);
    str->len += len;
    str->data[str->len] = 0;
}

void string_append_file(string_t *str, FILE *file) {
    if (!file) return;
    fseek(file, 0, 2);
    size_t fsize = ftell(file);
    str->data = (char*)creserve(str->data, &str->cap, str->len, fsize, 1);
    fseek(file, 0, 0);
    fread(str->data + str->len, fsize, 1, file);
    str->len += fsize;
    str->data[str->len] = 0;
}

void string_flush_to_file(string_t *str, FILE *file) {
    if (!file) return;
    fseek(file, 0, 0);
    fwrite(str->data, str->len, 1, file);
}

#endif
