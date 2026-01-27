#include "dodo.h"
#include "dodoc_runtime.h"
#include <stdio.h>
#include <string.h>

extern Value run_function(const Program*, const char*);

DoDoError execute_dodo(const DoDoContext *ctx) {
    printf("Running DoDo-C program...\n");

    Value v = run_function(ctx->final_program, "main");

    if (v.kind == VAL_INT)
        printf("Program returned: %ld\n", v.u.i);
    else if (v.kind == VAL_BOOL)
        printf("Program returned: %s\n", v.u.b ? "true" : "false");
    else
        printf("Program returned: Unit\n");

    return DODO_OK;
}
