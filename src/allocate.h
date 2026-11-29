#ifndef allocate_h
#define allocate_h 1

#include "./common.h"
#include "./error.h"

void delete(void *data) {
    if (data) free(data);
}

void *allocate(size_t size, size_t one) {
    if (!size || !one) return 0;
    void *p = malloc(size * one);
    if (!p) fatal(fatal_error_bad_allocate);
    return p;
}

void *callocate(size_t size, size_t one) {
    if (!size || !one) return 0;
    void *p = calloc(size, one);
    if (!p) fatal(fatal_error_bad_allocate);
    return p;
}

void *reallocate(void *data, size_t size, size_t one) {
    if (!size || !one) {
        delete(data);
        return 0;
    }
    void *p;
    if (data) p = realloc(data, size * one);
    else p = malloc(size * one);
    if (!p) {
        if (data) free(data);
        fatal(fatal_error_bad_allocate);
    }
    return p;
}

void *creallocate(void *data, size_t cap, size_t size, size_t one) {
    void *p = reallocate(data, size, one);
    if (size > cap) memset(p, 0, (size - cap) * one);
    return p;
}

void *reserve(void *data, size_t *cap, size_t size, size_t need, size_t one) {
    size_t vcap = cap ? *cap : 0;
    if ((size + need) >= vcap) {
        size_t ncap = vcap ? (vcap << 1) : 1;
        while ((size + need) >= ncap) ncap <<= 1;
        void *p = reallocate(data, ncap, one);
        if (cap) *cap = ncap;
        return p;
    }
    return data;
}

void *creserve(void *data, size_t *cap, size_t size, size_t need, size_t one) {
    size_t vcap = cap ? *cap : 0;
    if ((size + need) >= vcap) {
        size_t ncap = vcap ? (vcap << 1) : 1;
        while ((size + need) >= ncap) ncap <<= 1;
        void *p = creallocate(data, vcap, ncap, one);
        if (cap) *cap = ncap;
        return p;
    }
    return data;
}

void *append(void *data, size_t *cap, size_t *size, const void *el, size_t one) {
    if (!el || !one) return data;
    size_t vsize = size ? *size : 0;
    data = reserve(data, cap, vsize, 1, one);
    memcpy((char*)data + (vsize * one), el, one);
    if (size) *size += 1;
    return data;
}

void *cappend(void *data, size_t *cap, size_t *size, const void *el, size_t one) {
    if (!el || !one) return data;
    size_t vsize = size ? *size : 0;
    data = creserve(data, cap, vsize, 1, one);
    memcpy((char*)data + (vsize * one), el, one);
    if (size) *size += 1;
    return data;
}

void *append_at(void *data, size_t *cap, size_t *size, const void *el, size_t i, size_t one) {
    if (!el || !one) return data;
    size_t vsize = size ? *size : 0;
    data = reserve(data, cap, vsize, 1, one);
    memmove((char*)data + ((i + 1) * one), (char*)data + (i * one), (vsize - i) * one);
    if (size) *size += 1;
    return data;
}

void *cappend_at(void *data, size_t *cap, size_t *size, const void *el, size_t i, size_t one) {
    if (!el || !one) return data;
    size_t vsize = size ? *size : 0;
    data = creserve(data, cap, vsize, 1, one);
    memmove((char*)data + ((i + 1) * one), (char*)data + (i * one), (vsize - i) * one);
    if (size) *size += 1;
    return data;
}

void pop_at(void *data, size_t *size, size_t i, size_t one) {
    if (!one) return;
    size_t vsize = size ? *size : 0;
    if (vsize) {
        memmove((char*)data + ((i + 1) * one), (char*)data + (i * one), (vsize - i - 1) * one);
        if (size) *size -= 1;
    }
}

#endif
