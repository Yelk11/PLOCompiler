#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>
#include "tok.h"

typedef struct lexer_T{
    char* src;      // source code
    char c;         // current charector
    unsigned int i; // iterator
    int line;
    int col;
}lexer_T;

lexer_T* init_lexer(char* src);

token_t* lexer_next_token(lexer_T* lexer);


char lexer_peek(lexer_T* lexer, int offset);

token_t* lexer_peek_next_token(lexer_T* lexer, int words);

void lexer_advance(lexer_T* lexer);

token_t* lexer_advance_current(lexer_T* lexer, int type);

token_t* lexer_advance_with(lexer_T* lexer, token_t* token);

void lexer_skip_whitespace(lexer_T* lexer);

void lexer_skip_comment(lexer_T* lexer);

token_t *lexer_parse_constant(lexer_T *lexer);

token_t* lexer_parse_id(lexer_T* lexer);

token_t* lexer_parse_number(lexer_T* lexer);

token_t* lexer_parse_string(lexer_T* lexer);

token_t *lexer_parse_char(lexer_T *lexer);

#endif