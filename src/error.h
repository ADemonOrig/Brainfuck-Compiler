#ifndef error_h
#define error_h 1

#include "./common.h"

#define fatal_error_bad_allocate "bad allocate memory"

typedef int error_t;

size_t detail_warning_count = 0;
size_t detail_error_count = 0;

void detail_print_start_note(void) {
    fprintf(stderr, ":\n");
}

void detail_print_end_note(void) {
    fprintf(stderr, "\n\n");
}

void detail_print_castom_note(const char *name, const char *color) {
    if (name && color) fprintf(stderr, "\x1b[38;2;%sm%s\x1b[0m", color, name);
}

void detail_print_note(void) {
    detail_print_castom_note("note", "70;255;220");
}

void detail_print_warning(void) {
    detail_print_castom_note("warning", "255;130;70");
}

void detail_print_error(void) {
    detail_print_castom_note("error", "255;70;70");
}

void detail_print_close_notes(void) {
    if (detail_warning_count) {
        fprintf(stderr, "count ");
        detail_print_warning();
        fprintf(stderr, ": %zu", detail_warning_count);
        detail_print_end_note();
    }
    if (detail_error_count) {
        fprintf(stderr, "count ");
        detail_print_error();
        fprintf(stderr, ": %zu", detail_error_count);
        detail_print_end_note();
    }
}

void detail_print_fatal(void) {
    detail_print_close_notes();
    detail_print_castom_note("fatal", "190;70;255");
    fprintf(stderr, " ");
    detail_print_error();
}

void detail_castom_error(void (*handler_print_note)(void), const char *fmt, va_list ap) {
    if (handler_print_note) handler_print_note();
    detail_print_start_note();
    if (fmt) vfprintf(stderr, fmt, ap);
    detail_print_end_note();
    va_end(ap);
}

void note_nil(const char *fmt, ...) {
}

void note(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    detail_castom_error(detail_print_note, fmt, ap);
}

void warning(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    detail_castom_error(detail_print_warning, fmt, ap);
    detail_warning_count++;
}

void error(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    detail_castom_error(detail_print_error, fmt, ap);
    detail_error_count++;
}

void fatal(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    detail_castom_error(detail_print_fatal, fmt, ap);
    exit(1);
}

#endif
