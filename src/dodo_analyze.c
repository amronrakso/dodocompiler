#include "dodo.h"
#include "dodoc_parser.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static void *analyze_hazards(const char *src) {
    (void)src;
    return NULL; /* v0.1 placeholder */
}

static int matches_pattern(const Program *candidate, const Program *pattern) {
    if (!pattern) return 1;
    if (candidate->func_count != pattern->func_count)
        return 0;

    for (int i = 0; i < pattern->func_count; i++) {
        const Function *pf = &pattern->funcs[i];
        const Function *cf = &candidate->funcs[i];

        if (strcmp(pf->name, cf->name) != 0)
            return 0;
        if (pf->param_count != cf->param_count)
            return 0;
    }
    return 1;
}

static Program *clone_program(const Program *src) {
    Program *p = malloc(sizeof(Program));
    memcpy(p, src, sizeof(Program));
    return p;
}

static Program *regenerate_from_pattern(
    const Program *pattern,
    const Program *intent,
    const void    *hazards
) {
    (void)intent;
    (void)hazards;
    return clone_program(pattern);
}

DoDoError analyze_dodo(const DoDoFile *file, DoDoContext *ctx) {
    Parser p;
    DoDoError err;

    memset(ctx, 0, sizeof(*ctx));

    if (file->brut) {
        parser_init(&p, file->brut->raw);
        ctx->intent = parse_program(&p);
    }

    if (file->bad) {
        ctx->hazards = analyze_hazards(file->bad->raw);
    }

    if (file->well) {
        parser_init(&p, file->well->raw);
        ctx->pattern = parse_program(&p);
        if (p.err != DODO_OK) return DODO_ERR_PARSE;
    }

    parser_init(&p, file->corrected->raw);
    Program *candidate = parse_program(&p);
    if (p.err != DODO_OK) return DODO_ERR_PARSE;

    Program *final_prog = NULL;

    if (ctx->pattern && !matches_pattern(candidate, ctx->pattern)) {
        final_prog = regenerate_from_pattern(ctx->pattern, ctx->intent, ctx->hazards);
    } else {
        final_prog = candidate;
    }

    extern DoDoError check_dodoc(const Program*);
    err = check_dodoc(final_prog);
    if (err != DODO_OK) return err;

    ctx->final_program = final_prog;
    return DODO_OK;
}
