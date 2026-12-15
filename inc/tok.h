#ifndef TOK_H
#define TOK_H

#define MAX_LEXEME 255


typedef enum {
    TOK_EOF,
    TOK_ERROR,
    TOK_IDENT,
    TOK_NUMBER,
    /* Keywords */
    TOK_CONST,
    TOK_VAR,
    TOK_PROCEDURE,
    TOK_CALL,
    TOK_BEGIN,
    TOK_END,
    TOK_IF,
    TOK_THEN,
    TOK_WHILE,
    TOK_DO,
    TOK_ODD,
    /* Operators & Punctuation */
    TOK_PLUS,
    TOK_MINUS,
    TOK_MULT,
    TOK_SLASH,
    TOK_EQL,     /* =  */
    TOK_NEQ,     /* #  */
    TOK_LSS,     /* <  */
    TOK_LEQ,     /* <= */
    TOK_GTR,     /* >  */
    TOK_GEQ,     /* >= */
    TOK_BECOMES, /* := */
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_COMMA,
    TOK_SEMICOLON,
    TOK_PERIOD,
    TOK_QMARK,   /* ? (read)  */
    TOK_EMARK    /* ! (write) */

} token_t;



tok_to_string(token_t tok);
string_to_tok(char* str);

#endif