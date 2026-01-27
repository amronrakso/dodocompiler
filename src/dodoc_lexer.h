#ifndef DODOC_LEXER_H
#define DODOC_LEXER_H

typedef enum {
    TOK_EOF = 0,
    TOK_FN,
    TOK_LET,
    TOK_RETURN,
    TOK_OWN,
    TOK_BORROW,
    TOK_MUT,
    TOK_IMM,
    TOK_ARROW,      // ->
    TOK_LPAREN,     // (
    TOK_RPAREN,     // )
    TOK_LBRACE,     // {
    TOK_RBRACE,     // }
    TOK_COMMA,      // ,
    TOK_SEMI,       // ;
    TOK_EQ,         // =
    TOK_IDENT,
    TOK_INT,
    TOK_BOOL
} TokenKind;

typedef struct {
    TokenKind kind;
    const char *lexeme;
    int length;
    long int_val;
    int bool_val;
} Token;

typedef struct {
    const char *src;
    int pos;
} Lexer;

void lexer_init(Lexer *lx, const char *src);
Token lexer_next(Lexer *lx);

#endif
