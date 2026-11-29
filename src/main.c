#include "./const.h"
#include "./args.h"
#include "./bfc.h"

typedef void (*error_handler_t)(const char *fmt, ...);

error_handler_t error_handler(bool no_error, bool no_warning) {
    error_handler_t handler = error;
    if (no_error) {
        if (no_warning) handler = note_nil;
        else handler = warning;
    }
    return handler;
}

int main(int argc, char **argv) {

    #define _version "0.2"
    #define _print_version() fprintf(stderr, "version: %s", _version)
    #define _print_help() print_help(stderr, argv[0], argrs, argrss, margrs, margrss)

    argr_t argrs[] = {
        { (const char*[]){ "-h", "-help", 0 }, true, "this info", false },
        { (const char*[]){ "-v", "-version", 0 }, true, "version", false },
        { (const char*[]){ "-V", "-verbose", 0 }, true, "compe time info", false },
        { (const char*[]){ "-f", "-i", "-fi", "-if", "-file", "-input-file", "-file-input", 0, }, false, "append file", true },
        { (const char*[]){ "-o", "-fo", "-of", "-output", "-output-file", "-file-output", 0 }, false, "flush to file", true },
        { (const char*[]){ "-", "-s", "-si", "-is", "-string", "-input-string", "-string-input", 0 }, false, "append text", true },
        { (const char*[]){ "-so", "-os", "-output-string", "-string-output", 0 }, true, "print result", false },
        { (const char*[]){ "-n", "-N", "-cells", "-count", "-count-cells", "-cells-count", 0 }, false, "size brainfuck take memory", false },
        { (const char*[]){ "-lo", "-O", "-ol", "-level", "-optim", "-level-optim" "-optim-level", 0 }, false, "level optimization", false },
        { (const char*[]){ "-l", "-L", "-lang", "-language", 0 }, false, "language", false },
        { (const char*[]){ "-brainfuck", "-bf", "-assembly", "-asm", "-c", "-c++", "-cpp", "-rust", "-rs", "-python", "-py", "-ruby", "-rb", "-shell", "-sh", 0 }, true, "language", false },
        { (const char*[]){ "-ne", "-no-error", 0 }, true, "no error, only warning and fatal error", false },
        { (const char*[]){ "-nw", "-dw", "-no-warning", "-disable-warning", 0 }, true, "disable warning messages", false },
    };
    size_t argrss = sizeof(argrs) / sizeof(argr_t);

    const margr_t margrs[] = {
        { "-f", "-s", "-f" },
        { "-f", "-f", "-s" },
        { "-so", "-o", "-s" },
        { "-so", "-s", "-o" }
    };
    size_t margrss = sizeof(margrs) / sizeof(margr_t);

    if (argc <= 1) {
        _print_help();
        detail_print_end_note();
        _print_version();
        detail_print_end_note();
        return 0;
    }

    args_t *args = argv_parse(argc, argv, argrs, argrss, margrs, margrss, 3);

    bfc_t *bfc = bfc_init();

    bool printed_help = false;
    bool printed_version = false;
    bool print_result = false;
    bool no_error = false;
    bool no_warning = false;

    char **output_files = 0;
    size_t output_files_count = 0;
    size_t output_files_cap = 0;

    for (size_t i = 0; i < args->argss; i++) {
        arg_t *arg = args->args[i];
        if (strcmp(arg->name, "-h") == 0) {
            if (!printed_help) {
                detail_print_note();
                detail_print_start_note();
                _print_help();
                detail_print_end_note();
            }
            printed_help = true;
        }
        else if (strcmp(arg->name, "-v") == 0) {
            if (!printed_version) {
                detail_print_note();
                detail_print_start_note();
                _print_version();
                detail_print_end_note();
            }
            printed_version = true;
        }
        else if (strcmp(arg->name, "-V") == 0) {
            bfc->verbose = true;
        }
        else if (strcmp(arg->name, "-so") == 0) {
            print_result = true;
        }
        else if (strcmp(arg->name, "-ne") == 0) {
            no_error = true;
        }
        else if (strcmp(arg->name, "-nw") == 0) {
            no_warning = true;
        }
        else if (strcmp(arg->name, "-n") == 0) {
            int64_t size = detail_string_to_int64(arg->value);
            if (!size) error_handler(no_error, no_warning)("bad size brainfuck take memory \"%s\"", arg->value);
            bfc->count_cells = size;
        }
        else if (strcmp(arg->name, "-o") == 0) {
            char *path = detail_strdup(arg->value);
            output_files = (char**)append(output_files, &output_files_cap, &output_files_count, &path, sizeof(char*));
        }
    }

    for (size_t i = 0; i < args->argss; i++) {
        arg_t *arg = args->args[i];
        if (strcmp(arg->name, "-") == 0) {
            size_t start_pos_check_loops = bfc->code->len;
            string_append_string(bfc->code, arg->value);
            error_loops_t *eloops = bf_check_loops(bfc->code->data + start_pos_check_loops);
            error_handler_t handler = error_handler(no_error, no_warning);
            for (size_t i = 0; i < eloops->size; i++) handler("%sclosed loop %c on line %zu and column %zu in %s \"%s\"", (eloops->loops[i].loop == '[') ? "un" : "", eloops->loops[i].loop, eloops->loops[i].line, eloops->loops[i].column, (strcmp(arg->name, "-") == 0) ? "string" : "file", arg->value);
            if (no_error) bf_append_error_loops(eloops, &bfc->code->data, &bfc->code->cap, &bfc->code->len);
            error_loops_free(eloops);
        }
        else if (strcmp(arg->name, "-f") == 0) {
            FILE *file = fopen(arg->value, "rb");
            if (!file) error_handler(no_error, no_warning)("cannot open file \"%s\"", arg->value);
            size_t start_pos_check_loops = bfc->code->len;
            string_append_file(bfc->code, file);
            if (file) fclose(file);
            error_loops_t *eloops = bf_check_loops(bfc->code->data + start_pos_check_loops);
            error_handler_t handler = error_handler(no_error, no_warning);
            for (size_t i = 0; i < eloops->size; i++) handler("%sclosed loop %c on line %zu and column %zu in %s \"%s\"", (eloops->loops[i].loop == '[') ? "un" : "", eloops->loops[i].loop, eloops->loops[i].line, eloops->loops[i].column, (strcmp(arg->name, "-") == 0) ? "string" : "file", arg->value);
            if (no_error) bf_append_error_loops(eloops, &bfc->code->data, &bfc->code->cap, &bfc->code->len);
            error_loops_free(eloops);
        }
        arg_free(arg);
        args->args[i] = 0;
    }

    if (detail_error_count || detail_warning_count) detail_print_close_notes();
    if (detail_error_count) exit(1);

    bfc_compile(bfc);

    if (print_result) printf("%s\n", bfc->result->data);

    for (size_t i = 0; i < output_files_count; i++) {
        FILE *file = fopen(output_files[i], "wb");
        if (!file) error_handler(no_error, no_warning)("cannot open file \"%s\"", output_files[i]);
        string_flush_to_file(bfc->code, file);
        if (file) fclose(file);
        delete(output_files[i]);
    }
    delete(output_files);

    return 0;
}
