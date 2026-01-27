#include "dodoc_lexer.h"
#include <ctype.h>
#include <string.h>

static void skip_ws(Lexer *lx) {
    while (lx->src[lx->pos] == ' ' ||
           lx->src[lx->pos] == '\t' ||
           lx->src[lx->pos] == '\n' ||
           lx->src[lx->pos] == '\r') {
        lx->pos++;
    }
}

void lexer_init(Lexer *lx, const char *src) {
    lx->src = src;
    lx->pos = 0;
}

Token lexer_next(Lexer *lx) {
    skip_ws(lx);

    Token t;
    t.lexeme = &lx->src[lx->pos];
    t.length = 1;
    t.int_val = 0;
    t.bool_val = 0;

    char c = lx->src[lx->pos];
    if (c == '\0') {
        t.kind = TOK_EOF;
        t.length = 0;
        return t;
    }

    if (c == '(') { lx->pos++; t.kind = TOK_LPAREN; return t; }
    if (c == ')') { lx->pos++; t.kind = TOK_RPAREN; return t; }
    if (c == '{') { lx->pos++; t.kind = TOK_LBRACE; return t; }
    if (c == '}') { lx->pos++; t.kind = TOK_RBRACE; return t; }
    if (c == ',') { lx->pos++; t.kind = TOK_COMMA; return t; }
    if (c == ';') { lx->pos++; t.kind = TOK_SEMI; return t; }
    if (c == '=') { lx->pos++; t.kind = TOK_EQ; return t; }

    if (c == '-' && lx->src[lx->pos + 1] == '>') {
        t.kind = TOK_ARROW;
        t.length = 2;
        lx->pos += 2;
        return t;
    }

    if (isdigit((unsigned char)c)) {
        int start = lx->pos;
        long val = 0;
        while (isdigit((unsigned char)lx->src[lx->pos])) {
            val = val * 10 + (lx->src[lx->pos] - '0');
            lx->pos++;
        }
        t.kind = TOK_INT;
        t.lexeme = &lx->src[start];
        t.length = lx->pos - start;
        t.int_val = val;
        return t;
    }

    if (isalpha((unsigned char)c) || c == '_') {
        int start = lx->pos;
        lx->pos++;
        while (isalnum((unsigned char)lx->src[lx->pos]) ||
               lx->src[lx->pos] == '_') {
            lx->pos++;
        }
        t.lexeme = &lx->src[start];
        t.length = lx->pos - start;

        if (strncmp(t.lexeme, "fn", t.length) == 0)    { t.kind = TOK_FN; return t; }
        if (strncmp(t.lexeme, "let", t.length) == 0)   { t.kind = TOK_LET; return t; }
        if (strncmp(t.lexeme, "return", t.length) == 0){ t.kind = TOK_RETURN; return t; }
        if (strncmp(t.lexeme, "own", t.length) == 0)   { t.kind = TOK_OWN; return t; }
        if (strncmp(t.lexeme, "borrow", t.length) == 0){ t.kind = TOK_BORROW; return t; }
        if (strncmp(t.lexeme, "mut", t.length) == 0)   { t.kind = TOK_MUT; return t; }
        if (strncmp(t.lexeme, "imm", t.length) == 0)   { t.kind = TOK_IMM; return t; }
        if (strncmp(t.lexeme, "true", t.length) == 0)  { t.kind = TOK_BOOL; t.bool_val = 1; return t; }
        if (strncmp(t.lexeme, "false", t.length) == 0) { t.kind = TOK_BOOL; t.bool_val = 0; return t; }

        t.kind = TOK_IDENT;
        return t;
    }

    lx->pos++;
    t.kind = TOK_EOF;
    t.length = 0;
    return t;
}
