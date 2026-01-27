#ifndef DODOC_RUNTIME_H
#define DODOC_RUNTIME_H

typedef enum {
    VAL_INT,
    VAL_BOOL,
    VAL_UNIT
} ValueKind;

typedef struct {
    ValueKind kind;
    union {
        long i;
        int b;
    } u;
} Value;

#endif
