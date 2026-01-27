#include "dodo.h"
#include <stdio.h>

extern DoDoError parse_dodo_markup(const char*, DoDoFile*);
extern DoDoError analyze_dodo(const DoDoFile*, DoDoContext*);
extern DoDoError execute_dodo(const DoDoContext*);

DoDoError compile_and_run_dodo(const char *src) {
    DoDoFile file;
    DoDoContext ctx;

    DoDoError err = parse_dodo_markup(src, &file);
    if (err != DODO_OK) {
        fprintf(stderr, "Markup parse error\n");
        return err;
    }

    err = analyze_dodo(&file, &ctx);
    if (err != DODO_OK) {
        fprintf(stderr, "Analyze error: %d\n", err);
        return err;
    }

    err = execute_dodo(&ctx);
    if (err != DODO_OK) {
        fprintf(stderr, "Execution error: %d\n", err);
        return err;
    }

    return DODO_OK;
}
