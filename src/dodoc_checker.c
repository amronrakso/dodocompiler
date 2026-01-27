#include "dodo.h"
#include <string.h>
#include <stdlib.h>

typedef enum {
    VAR_UNINIT,
    VAR_OWN_VALID,
    VAR_OWN_MOVED,
    VAR_BORROW_IMM,
    VAR_BORROW_MUT
} VarState;

typedef struct {
    char *name;
    Ownership ownership;
    Mutability mutability;
    VarState state;
} VarEntry;

#define MAX_VARS 128

typedef struct {
    VarEntry vars[MAX_VARS];
    int count;
} OwnershipEnv;

static void env_init(OwnershipEnv *env) {
    env->count = 0;
}

static VarEntry *env_lookup(OwnershipEnv *env, const char *name) {
    for (int i = 0; i < env->count; i++) {
        if (strcmp(env->vars[i].name, name) == 0)
            return &env->vars[i];
    }
    return NULL;
}

static DoDoError env_add_var(OwnershipEnv *env,
                             const char *name,
                             Ownership own,
                             Mutability mut) {
    if (env->count >= MAX_VARS)
        return DODO_ERR_INTERNAL;

    VarEntry *v = &env->vars[env->count++];
    v->name = strdup(name);
    v->ownership = own;
    v->mutability = mut;
    v->state = VAR_UNINIT;

    return DODO_OK;
}

static DoDoError env_assign(OwnershipEnv *env, const char *name) {
    VarEntry *v = env_lookup(env, name);
    if (!v) return DODO_ERR_OWNERSHIP;

    if (v->ownership == OWN) {
        if (v->state == VAR_OWN_MOVED)
            return DODO_ERR_OWNERSHIP;
        v->state = VAR_OWN_VALID;
    } else {
        v->state = (v->mutability == MUT ? VAR_BORROW_MUT : VAR_BORROW_IMM);
    }

    return DODO_OK;
}

static DoDoError env_move(OwnershipEnv *env, const char *name) {
    VarEntry *v = env_lookup(env, name);
    if (!v) return DODO_ERR_OWNERSHIP;

    if (v->ownership != OWN)
        return DODO_ERR_OWNERSHIP;

    if (v->state != VAR_OWN_VALID)
        return DODO_ERR_OWNERSHIP;

    v->state = VAR_OWN_MOVED;
    return DODO_OK;
}

static DoDoError check_expr(const Expr *e, OwnershipEnv *env);

static DoDoError check_stmt(const Stmt *s, OwnershipEnv *env) {
    switch (s->kind) {

    case STMT_LET:
        env_add_var(env, s->let.name, s->let.ownership, s->let.mutability);
        return check_expr(&s->let.expr, env);

    case STMT_ASSIGN:
        return env_assign(env, s->assign.name);

    case STMT_RETURN:
        return check_expr(&s->ret.expr, env);

    case STMT_EXPR:
        return check_expr(&s->expr, env);
    }

    return DODO_OK;
}

static DoDoError check_expr(const Expr *e, OwnershipEnv *env) {
    switch (e->kind) {

    case EXPR_IDENT: {
        VarEntry *v = env_lookup(env, e->u.ident.name);
        if (!v) return DODO_ERR_OWNERSHIP;
        if (v->state == VAR_OWN_MOVED)
            return DODO_ERR_OWNERSHIP;
        return DODO_OK;
    }

    case EXPR_CALL:
        for (int i = 0; i < e->u.call.arg_count; i++) {
            DoDoError err = check_expr(&e->u.call.args[i], env);
            if (err != DODO_OK) return err;

            if (e->u.call.args[i].kind == EXPR_IDENT)
                env_move(env, e->u.call.args[i].u.ident.name);
        }
        return DODO_OK;

    case EXPR_INT:
    case EXPR_BOOL:
        return DODO_OK;
    }

    return DODO_OK;
}

static DoDoError check_function(Function *f) {
    OwnershipEnv env;
    env_init(&env);

    for (int i = 0; i < f->param_count; i++) {
        Param *p = &f->params[i];
        env_add_var(&env, p->name, p->ownership, p->mutability);

        VarEntry *v = env_lookup(&env, p->name);
        v->state = (p->ownership == OWN ? VAR_OWN_VALID :
                   (p->mutability == MUT ? VAR_BORROW_MUT : VAR_BORROW_IMM));
    }

    for (int i = 0; i < f->stmt_count; i++) {
        DoDoError err = check_stmt(&f->stmts[i], &env);
        if (err != DODO_OK) return err;
    }

    return DODO_OK;
}

DoDoError check_dodoc(const Program *prog) {
    for (int i = 0; i < prog->func_count; i++) {
        DoDoError err = check_function(&prog->funcs[i]);
        if (err != DODO_OK) return err;
    }
    return DODO_OK;
}
