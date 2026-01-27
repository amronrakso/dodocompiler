#include "dodoc_runtime.h"
#include <string.h>
#include <stdlib.h>

#define MAX_LOCALS 128

typedef struct {
    char *name;
    Value val;
} Local;

typedef struct {
    Local locals[MAX_LOCALS];
    int count;
} Env;

static void env_init(Env *env) {
    env->count = 0;
}

static void env_set(Env *env, const char *name, Value v) {
    for (int i = 0; i < env->count; i++) {
        if (strcmp(env->locals[i].name, name) == 0) {
            env->locals[i].val = v;
            return;
        }
    }
    env->locals[env->count].name = strdup(name);
    env->locals[env->count].val = v;
    env->count++;
}

static Value env_get(Env *env, const char *name) {
    for (int i = 0; i < env->count; i++) {
        if (strcmp(env->locals[i].name, name) == 0)
            return env->locals[i].val;
    }
    Value v = { .kind = VAL_UNIT };
    return v;
}
