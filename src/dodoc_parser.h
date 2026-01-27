#ifndef DODOC_PARSER_H
#define DODOC_PARSER_H

#include "dodoc_lexer.h"
#include "dodo.h"

typedef struct {
    Lexer lx;
    Token current;
    DoDoError err;
} Parser;

void parser_init(Parser *p, const char *src);
Program *parse_program(Parser *p);

#endif
