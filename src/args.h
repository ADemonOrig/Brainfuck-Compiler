#ifndef args_h
#define args_h 1

#include "./const.h"

char **argv_dup(int argc, char **argv) {
    char **nargv = (char**)allocate(argc + 1, sizeof(char*));
    for (size_t i = 0; i < argc; i++) {
        size_t len = strlen(argv[i]);
        char *arg = (char*)allocate(len + 1, 1);
        memcpy(arg, argv[i], len);
        arg[len] = 0;
        nargv[i] = arg;
    }
    nargv[argc] = 0;
    return nargv;
}

void argv_free(void *argv) {
    for (char **arg = (char**)argv; *arg; arg++) delete(*arg);
    delete(argv);
}

void argv_append_at(int *argc, char **argv, const char *arg, int index) {
    memmove(argv + index + 1, argv + index, (*argc - index) * sizeof(char*));
    argv[index] = detail_strdup(arg);
    *argc += 1;
    argv[*argc] = 0;
}

void argv_pop_at(int *argc, char **argv, int index) {
    memmove(argv + index, argv + index + 1, (*argc - index - 1) * sizeof(char*));
    *argc -= 1;
    argv[*argc] = 0;
}

typedef struct detail_argr_s {
    const char **names;
    bool is_flag;
    const char *msg;
    bool more_value;
} argr_t;

typedef struct detail_margr_s {
    const char *dest;
    const char *src1;
    const char *src2;
} margr_t;

typedef struct detail_arg_s {
    char *name;
    char *value;
} arg_t;

arg_t *arg_init(void) {
    return (arg_t*)callocate(1, sizeof(arg_t));
}

void arg_free(void *arg) {
    delete(((arg_t*)arg)->name);
    delete(((arg_t*)arg)->value);
    delete(arg);
}

void arg_set_name(arg_t *arg, const char *name) {
    delete(arg->name);
    arg->name = detail_strdup(name);
}

void arg_set_value(arg_t *arg, const char *value) {
    delete(arg->value);
    arg->value = detail_strdup(value);
}

typedef struct detail_args_s {
    arg_t **args;
    size_t argss;
    size_t argsc;
} args_t;

args_t *args_init(void) {
    return (args_t*)callocate(1, sizeof(args_t));
}

void args_free(void *data) {
    for (size_t i = 0; i < ((args_t*)data)->argss; i++) arg_free(((args_t*)data)->args[i]);
    delete(((args_t*)data)->args);
    delete(data);
}

void args_append(args_t *args, const char *name, const char *value) {
    arg_t *arg = arg_init();
    arg_set_name(arg, name);
    arg_set_value(arg, value);
    args->args = append(args->args, &args->argsc, &args->argss, &arg, sizeof(arg_t*));
}

void args_pop_at(args_t *args, size_t index) {
    arg_free(args->args[index]);
    pop_at(args->args, &args->argss, index, sizeof(arg_t*));
}

void args_append_at(args_t *args, const char *name, const char *value, size_t index) {
    arg_t *arg = arg_init();
    arg_set_name(arg, name);
    arg_set_value(arg, value);
    args->args = append_at(args->args, &args->argsc, &args->argss, &arg, index, sizeof(arg_t*));
}

args_t *argv_parse(int argc, char **argv, const argr_t *argrs, size_t argrss, const margr_t *margrs, size_t margrss, size_t istd) {
    argv = argv_dup(argc, argv);
    for (size_t j = 0; j < argrss; j++) {
        for (size_t k = 0; argrs[j].names[k]; k++) {
            for (int i = 1; i < argc; i++) {
                if (strcmp(argv[i], argrs[j].names[k]) == 0) argv[i] = detail_strdup(argrs[j].names[0]);
            }
        }
    }
    for (int i = 1; i < argc; i++) {
        for (size_t j = 0; j < margrss; j++) {
            if ((strcmp(argv[i], margrs[j].src1) == 0) && (strcmp(argv[i + 1], margrs[j].src2) == 0)) {
                argv_pop_at(&argc, argv, i);
                argv_pop_at(&argc, argv, i);
                argv_append_at(&argc, argv, margrs[j].dest, i);
            }
        }
    }
    args_t *args = args_init();
    for (int i = 1; i < argc; i++) {
        const char *value = 0;
        const char *name = 0;
        for (size_t j = 0; j < argrss; j++) {
            if (strcmp(argv[i], argrs[j].names[0]) == 0) {
                name = argv[i];
                if (!argrs[j].is_flag) {
                    value = argv[i + 1];
                    i++;
                }
                break;
            }
        }
        if (!name) {
            value = argv[i];
            name = argrs[istd].names[0];
        }
        args_append(args, name, value);
        delete(argv[i]);
    }
    delete(argv);
    return args;
}

void print_help(FILE *file, const char *prog, const argr_t *argrs, size_t argrss, const margr_t *margrs, size_t margrss) {
    fprintf(file, "usage %s:\n\n", prog ? prog : "");
    for (size_t i = 0; i < argrss; i++) {
        for (size_t k = 0; argrs[i].names[k]; k++) fprintf(file, "%s%s", k ? ", " : "  ", argrs[i].names[k]);
        if (!argrs[i].is_flag) {
            if (argrs[i].more_value) fprintf(file, " [[value]]");
            else fprintf(file, " [value]");
        }
        fprintf(file, "\n");
        if (argrs[i].msg) fprintf(file, "      %s\n", argrs[i].msg);
        fprintf(file, "\n");
    }
    for (size_t i = 0; i < margrss; i++) fprintf(file, "  %s %s [%s]%c", margrs[i].src1, margrs[i].src2, margrs[i].dest, (i < (margrss - 1)) ? '\n' : ' ');
}

#endif
