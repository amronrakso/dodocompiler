#ifndef DODO_H
#define DODO_H

typedef enum {
    DODO_OK = 0,
    DODO_ERR_PARSE,
    DODO_ERR_STRUCTURE,
    DODO_ERR_OWNERSHIP,
    DODO_ERR_INTERNAL
} DoDoError;

typedef struct {
    char *raw;
} Zone;

typedef struct {
    Zone *brut;
    Zone *bad;
    Zone *firstthrow;
    Zone *well;
    Zone *corrected;
} DoDoFile;

typedef enum { OWN, BORROW } Ownership;
typedef enum { MUT, IMM } Mutability;

typedef struct {
    char *name;
} Type;

typedef struct Expr Expr;
typedef struct Stmt Stmt;

typedef struct {
    char *name;
    Ownership ownership;
    Mutability mutability;
    Type type;
} Param;

typedef struct {
    char *name;
    int param_count;
    Param *params;
    Type ret_type;
    int stmt_count;
    Stmt *stmts;
} Function;

typedef struct {
    int func_count;
    Function *funcs;
} Program;

typedef enum {
    EXPR_IDENT,
    EXPR_CALL,
    EXPR_INT,
    EXPR_BOOL
} ExprKind;

struct Expr {
    ExprKind kind;
    union {
        struct { char *name; } ident;
        struct { char *name; int arg_count; Expr *args; } call;
        long int_val;
        int bool_val;
    } u;
};

typedef enum {
    STMT_LET,
    STMT_ASSIGN,
    STMT_RETURN,
    STMT_EXPR
} StmtKind;

struct Stmt {
    StmtKind kind;
    Expr expr;
    struct {
        Ownership ownership;
        Mutability mutability;
        Type type;
        char *name;
        Expr expr;
    } let;
    struct {
        char *name;
        Expr expr;
    } assign;
    struct {
        Expr expr;
    } ret;
};

typedef struct {
    Program *intent;
    void *hazards;
    Program *pattern;
    Program *final_program;
} DoDoContext;

#endif
