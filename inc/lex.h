#include "tok.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef enum {
    ST_START = 0,
    ST_IDENT,
    ST_NUMBER,
    ST_COLON,
    ST_LT,
    ST_GT,
    ST_DONE,
    ST_ERROR,
    ST_COUNT
} State;

typedef enum {
    CC_WS = 0,
    CC_ALPHA,
    CC_DIGIT,
    CC_COLON,
    CC_EQ,
    CC_LT,
    CC_GT,
    CC_SINGLE,  /* + - * / ( ) , ; . ? ! # */
    CC_EOF,
    CC_OTHER,
    CC_COUNT
} CharClass;


typedef struct {
    State next;
    bool consume;   /* Advance input cursor? */
    bool append;    /* Add char to token lexeme? */
} Rule;

typedef struct {
    const char *src;
    size_t pos;
    int line;
} Lexer;




static TokenType resolve_token_type(State prev_state, const char *lexeme);
Token next_token(Lexer *lex);

