#include "dodoc_parser.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static void advance(Parser *p) {
    p->current = lexer_next(&p->lx);
}

static int accept(Parser *p, TokenKind k) {
    if (p->current.kind == k) {
        advance(p);
        return 1;
    }
    return 0;
}

static void expect(Parser *p, TokenKind k) {
    if (!accept(p, k)) {
        p->err = DODO_ERR_PARSE;
    }
}

void parser_init(Parser *p, const char *src) {
    lexer_init(&p->lx, src);
    p->err = DODO_OK;
    advance(p);
}

static char *dup_lexeme(const Token *t) {
    char *s = malloc(t->length + 1);
    memcpy(s, t->lexeme, t->length);
    s[t->length] = '\0';
    return s;
}

static Param parse_param(Parser *p);
static Function parse_function(Parser *p);
static Stmt parse_stmt(Parser *p);
static Expr parse_expr(Parser *p);
static Expr parse_primary(Parser *p);

Program *parse_program(Parser *p) {
    Program *prog = malloc(sizeof(Program));
    prog->func_count = 0;
    prog->funcs = NULL;

    while (p->current.kind != TOK_EOF && p->err == DODO_OK) {
        prog->funcs = realloc(prog->funcs,
            sizeof(Function) * (prog->func_count + 1));
        prog->funcs[prog->func_count++] = parse_function(p);
    }

    return prog;
}

static Function parse_function(Parser *p) {
    Function f;
    memset(&f, 0, sizeof(f));

    expect(p, TOK_FN);

    if (p->current.kind != TOK_IDENT) { p->err = DODO_ERR_PARSE; return f; }
    f.name = dup_lexeme(&p->current);
    advance(p);

    expect(p, TOK_LPAREN);

    f.param_count = 0;
    f.params = NULL;

    if (p->current.kind != TOK_RPAREN) {
        do {
            f.params = realloc(f.params, sizeof(Param) * (f.param_count + 1));
            f.params[f.param_count++] = parse_param(p);
        } while (accept(p, TOK_COMMA));
    }

    expect(p, TOK_RPAREN);
    expect(p, TOK_ARROW);

    if (p->current.kind != TOK_IDENT) { p->err = DODO_ERR_PARSE; return f; }
    f.ret_type.name = dup_lexeme(&p->current);
    advance(p);

    expect(p, TOK_LBRACE);

    f.stmt_count = 0;
    f.stmts = NULL;

    while (p->current.kind != TOK_RBRACE && p->err == DODO_OK) {
        f.stmts = realloc(f.stmts, sizeof(Stmt) * (f.stmt_count + 1));
        f.stmts[f.stmt_count++] = parse_stmt(p);
    }

    expect(p, TOK_RBRACE);

    return f;
}

static Param parse_param(Parser *p) {
    Param param;
    memset(&param, 0, sizeof(param));

    if (accept(p, TOK_OWN)) param.ownership = OWN;
    else if (accept(p, TOK_BORROW)) param.ownership = BORROW;
    else p->err = DODO_ERR_PARSE;

    if (accept(p, TOK_MUT)) param.mutability = MUT;
    else if (accept(p, TOK_IMM)) param.mutability = IMM;
    else p->err = DODO_ERR_PARSE;

    if (p->current.kind != TOK_IDENT) { p->err = DODO_ERR_PARSE; return param; }
    param.type.name = dup_lexeme(&p->current);
    advance(p);

    if (p->current.kind != TOK_IDENT) { p->err = DODO_ERR_PARSE; return param; }
    param.name = dup_lexeme(&p->current);
    advance(p);

    return param;
}

static Stmt parse_stmt(Parser *p) {
    Stmt s;
    memset(&s, 0, sizeof(s));

    if (accept(p, TOK_LET)) {
        s.kind = STMT_LET;

        if (accept(p, TOK_OWN)) s.let.ownership = OWN;
        else if (accept(p, TOK_BORROW)) s.let.ownership = BORROW;
        else p->err = DODO_ERR_PARSE;

        if (accept(p, TOK_MUT)) s.let.mutability = MUT;
        else if (accept(p, TOK_IMM)) s.let.mutability = IMM;
        else p->err = DODO_ERR_PARSE;

        if (p->current.kind != TOK_IDENT) { p->err = DODO_ERR_PARSE; return s; }
        s.let.type.name = dup_lexeme(&p->current);
        advance(p);

        if (p->current.kind != TOK_IDENT) { p->err = DODO_ERR_PARSE; return s; }
        s.let.name = dup_lexeme(&p->current);
        advance(p);

        expect(p, TOK_EQ);
        s.let.expr = parse_expr(p);
        expect(p, TOK_SEMI);
        return s;
    }

    if (accept(p, TOK_RETURN)) {
        s.kind = STMT_RETURN;
        s.ret.expr = parse_expr(p);
        expect(p, TOK_SEMI);
        return s;
    }

    if (p->current.kind == TOK_IDENT) {
        Token ident = p->current;
        advance(p);

        if (accept(p, TOK_EQ)) {
            s.kind = STMT_ASSIGN;
            s.assign.name = dup_lexeme(&ident);
            s.assign.expr = parse_expr(p);
            expect(p, TOK_SEMI);
            return s;
        }

        s.kind = STMT_EXPR;
        while (!accept(p, TOK_SEMI)) advance(p);
        return s;
    }

    s.kind = STMT_EXPR;
    while (!accept(p, TOK_SEMI)) advance(p);
    return s;
}

static Expr parse_expr(Parser *p) {
    return parse_primary(p);
}

static Expr parse_primary(Parser *p) {
    Expr e;
    memset(&e, 0, sizeof(e));

    if (p->current.kind == TOK_INT) {
        e.kind = EXPR_INT;
        e.u.int_val = p->current.int_val;
        advance(p);
        return e;
    }

    if (p->current.kind == TOK_BOOL) {
        e.kind = EXPR_BOOL;
        e.u.bool_val = p->current.bool_val;
        advance(p);
        return e;
    }

    if (p->current.kind == TOK_IDENT) {
        char *name = dup_lexeme(&p->current);
        advance(p);

        if (accept(p, TOK_LPAREN)) {
            e.kind = EXPR_CALL;
            e.u.call.name = name;
            e.u.call.arg_count = 0;
            e.u.call.args = NULL;

            if (!accept(p, TOK_RPAREN)) {
                do {
                    e.u.call.args = realloc(e.u.call.args,
                        sizeof(Expr) * (e.u.call.arg_count + 1));
                    e.u.call.args[e.u.call.arg_count++] = parse_expr(p);
                } while (accept(p, TOK_COMMA));
                expect(p, TOK_RPAREN);
            }
            return e;
        }

        e.kind = EXPR_IDENT;
        e.u.ident.name = name;
        return e;
    }

    p->err = DODO_ERR_PARSE;
    return e;
}
