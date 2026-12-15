#include "lex.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>

Lexer* init_lex(char* src)
{
    Lexer* lex = calloc(1, sizeof(Lexer));
    lex->pos = 0;
    lex->src = src;
    lex->line = 1;
    return lex;
}







token_t next_token(Lexer *lex)
{
    skip_white_space();
    skip_comment();
    
    


}





