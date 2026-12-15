#ifndef LEX_H
#define LEX_H

#include "tok.h"

typedef struct {
    const char *src;
    size_t pos;
    int line;
} Lexer;


Lexer* init_lex(char* src);


#endif