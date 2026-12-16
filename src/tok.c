#include "tok.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>



token_t *init_token(char *value, int type)
{
    token_t* tok = calloc(1, sizeof(token_t));
    tok->value = value;
    tok->type = type;
    return tok;
}


char* tok_to_string(int tok)
{
    switch(tok)
    {
        case TOK_EOF:
            return "EOF";
        case TOK_ERROR:
            return "ERROR";
        case TOK_IDENT:
            return "IDENT";
        case TOK_NUMBER:
            return "NUMBER";
        case TOK_CONST:
            return "const";
        case TOK_VAR:
            return "var";
        case TOK_PROCEDURE:
            return "procedure";
        case TOK_CALL:
            return "call";
        case TOK_BEGIN:
            return "begin";
        case TOK_END:
            return "end";
        case TOK_IF:
            return "if";
        case TOK_THEN:
            return "then";
        case TOK_ELSE:
            return "else";
        case TOK_WHILE:
            return "while";
        case TOK_DO:
            return "";
        case TOK_ODD:
            return "odd";
        case TOK_PLUS:
            return "plus";
        case TOK_MINUS:
            return "minus";
        case TOK_MULT:
            return "mult";
        case TOK_SLASH:
            return "slash";
        case TOK_EQL:
            return "equal";
        case TOK_NEQ:
            return "not equal";
        case TOK_LSS:
            return "<";
        case TOK_LEQ:
            return "<=";
        case TOK_GTR:
            return ">";
        case TOK_GEQ:
            return ">=";
        case TOK_BECOMES:
            return "becomes";
        case TOK_LPAREN:
            return "(";
        case TOK_RPAREN:
            return ")";
        case TOK_COMMA:
            return "comma";
        case TOK_SEMICOLON:
            return "semicolon";
        case TOK_PERIOD:
            return "period";
        case TOK_QMARK:
            return "question mark";
        case TOK_EMARK:
            return "exclamation mark";
        default:
            return "TOKEN NOT FOUND";
    }
    
}

