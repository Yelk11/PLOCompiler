#include "lex.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>

int is_next_token(lexer_T *lexer, char *str);

/*
    init_lexer

    initiates the lexer and returns a pointer to it
*/
lexer_T *init_lexer(char *src)
{
    lexer_T *lexer = calloc(1, sizeof(struct lexer_T));
    lexer->src = src;
    lexer->i = 0;
    lexer->c = lexer->src[lexer->i];
    lexer->line = 1;
    lexer->col = 1;
    return lexer;
}

/*
    lexer_next_token

    returns the next token in the lexer
*/
token_t *lexer_next_token(lexer_T *lexer)
{
    lexer_skip_whitespace(lexer);
    lexer_skip_comment(lexer);
    char *value = calloc(1, sizeof(char));

    while (lexer->i <= strlen(lexer->src))
    {

        if (isalpha(lexer->c))
        {
            free(value);
            return lexer_parse_id(lexer);
        }
        if (isdigit(lexer->c))
        {
            free(value);
            return lexer_parse_number(lexer);
        }

        switch (lexer->c)
        {
        case '.':
            if (is_next_token(lexer, "."))
            {
                return lexer_advance_current(lexer, TOK_PERIOD);
            }
        case '>':
            if (is_next_token(lexer, ">="))
            {
                return lexer_advance_current(lexer, TOK_GEQ);
            }
            if (is_next_token(lexer, ">"))
            {
                return lexer_advance_current(lexer, TOK_GTR);
            }
        case '<':
            if (is_next_token(lexer, "<="))
            {
                return lexer_advance_current(lexer, TOK_LEQ);
            }
            if (is_next_token(lexer, "<>"))
            {
                return lexer_advance_current(lexer, TOK_NEQ);
            }
            if (is_next_token(lexer, "<"))
            {
                return lexer_advance_current(lexer, TOK_LSS);
            }
        case '+':
            if (is_next_token(lexer, "+"))
            {
                return lexer_advance_current(lexer, TOK_PLUS);
            }
        case '-':
            if (is_next_token(lexer, "-"))
            {
                return lexer_advance_current(lexer, TOK_MINUS);
            }
        case '*':
            if (is_next_token(lexer, "*"))
            {
                return lexer_advance_current(lexer, TOK_MULT);
            }
        case '/':
            if (is_next_token(lexer, "/"))
            {
                return lexer_advance_current(lexer, TOK_SLASH);
            }
        case '=':
            if (is_next_token(lexer, "="))
            {
                return lexer_advance_current(lexer, TOK_EQL);
            }
        case '#':
            if (is_next_token(lexer, "#"))
            {
                return lexer_advance_current(lexer, TOK_NEQ);
            }
        case ';':
            if (is_next_token(lexer, ";"))
            {
                return lexer_advance_current(lexer, TOK_SEMICOLON);
            }
        case ',':
            if (is_next_token(lexer, ","))
            {
                return lexer_advance_current(lexer, TOK_COMMA);
            }
        case ':':
            if (is_next_token(lexer, ":="))
            {
                return lexer_advance_current(lexer, TOK_BECOMES);
            }
        case '(':
            if (is_next_token(lexer, "("))
            {
                return lexer_advance_current(lexer, TOK_LPAREN);
            }
        case ')':
            if (is_next_token(lexer, ")"))
            {
                return lexer_advance_current(lexer, TOK_RPAREN);
            }
        case '?':
            if (is_next_token(lexer, "?"))
            {
                return lexer_advance_current(lexer, TOK_QMARK);
            }
        case '!':
            if (is_next_token(lexer, "!"))
            {
                return lexer_advance_current(lexer, TOK_EMARK);
            }
        case '\0': // EOF
            return init_token(value, TOK_EOF);
        case '\xff':
            break;
        default:
            printf("[Lexer]: Unexpected character `%c` (%d)\n", lexer->c, (int)lexer->c);
            exit(1);
            break;
        }

        lexer_advance(lexer);
    }
    return init_token(value, TOK_EOF);
}



/*
    lexer_peek_next_token

    looks ahead a certain number of tokens (words) and returns that token
*/
token_t *lexer_peek_next_token(lexer_T *lexer, int words)
{
    lexer_T temp_lexer;

    temp_lexer = *lexer;
    for (int i = 0; i < (words); i++)
    {
        lexer_next_token(&temp_lexer);
    }
    return lexer_next_token(&temp_lexer);
}

/*
    is_next_token

    returns true if next token is a certain word
*/
int is_next_token(lexer_T *lexer, char *str)
{
    return strncmp(lexer->src + lexer->i, str, strlen(str)) == 0;
}

char lexer_peek(lexer_T *lexer, int offset)
{
    return lexer->src[lexer->i + offset];
}

void lexer_advance(lexer_T *lexer)
{
    if (lexer->c != '\0')
    {
        lexer->i += 1;
        lexer->c = lexer->src[lexer->i];
        if(lexer->c == '\n')
        {
            lexer->col = 1;
            lexer->line++;
        }else{
            lexer->col++;
        }
    }
}

token_t *lexer_advance_current(lexer_T *lexer, int type)
{
    size_t length = type == TOK_BECOMES || type == TOK_LEQ || type == TOK_GEQ ||
                    (type == TOK_NEQ && lexer->c == '<') ? 2 : 1;
    char *value = calloc(length + 1, sizeof(char));
    memcpy(value, lexer->src + lexer->i, length);

    token_t *token = init_token(value, type);
    for (size_t i = 0; i < length; i++)
    {
        lexer_advance(lexer);
    }

    return token;
}

token_t *lexer_advance_with(lexer_T *lexer, token_t *token)
{
    lexer_advance(lexer);
    return token;
}

void lexer_skip_whitespace(lexer_T *lexer)
{
    while (lexer->c == 13 || lexer->c == 10 || lexer->c == ' ' || lexer->c == '\t' || lexer->c == '\n')
        lexer_advance(lexer);
}

void lexer_skip_comment(lexer_T *lexer)
{
    for (;;)
    {
        lexer_skip_whitespace(lexer);

        if (lexer->c == '/' && lexer_peek(lexer, 1) == '/')
        {
            lexer_advance(lexer);
            lexer_advance(lexer);
            while (lexer->c != '\n' && lexer->c != '\0')
            {
                lexer_advance(lexer);
            }
            if (lexer->c == '\n')
            {
                lexer_advance(lexer);
            }
        }
        else if ((lexer->c == '/' && lexer_peek(lexer, 1) == '*') ||
                 (lexer->c == '(' && lexer_peek(lexer, 1) == '*'))
        {
            char closing = lexer->c == '/' ? '/' : ')';
            lexer_advance(lexer);
            lexer_advance(lexer);
            while (lexer->c != '\0' &&
                   !(lexer->c == '*' && lexer_peek(lexer, 1) == closing))
            {
                lexer_advance(lexer);
            }
            if (lexer->c == '\0')
            {
                fprintf(stderr, "[Lexer] Unterminated block comment\n");
                exit(EXIT_FAILURE);
            }
            lexer_advance(lexer);
            lexer_advance(lexer);
        }
        else
        {
            return;
        }
    }
}



static int equals_ignore_case(const char *left, const char *right)
{
    while (*left && *right)
    {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right))
        {
            return 0;
        }
        left++;
        right++;
    }
    return *left == '\0' && *right == '\0';
}

token_t *lexer_parse_id(lexer_T *lexer)
{
    size_t len = 0;
    size_t cap = 16;
    char *value = malloc(cap);
    if (!value) return NULL;

    // PL/0 identifiers start with a letter/_ (handled before calling) 
    // and can contain letters, digits, or underscores
    while (isalnum((unsigned char)lexer->c) || lexer->c == '_')
    {
        if (len + 1 >= cap)
        {
            cap *= 2;
            char *tmp = realloc(value, cap);
            if (!tmp)
            {
                free(value);
                return NULL;
            }
            value = tmp;
        }
        value[len++] = lexer->c;
        lexer_advance(lexer);
    }
    value[len] = '\0';

    // Standard PL/0 keywords
    if (equals_ignore_case(value, "const"))     return init_token(value, TOK_CONST);
    if (equals_ignore_case(value, "var"))       return init_token(value, TOK_VAR);
    if (equals_ignore_case(value, "procedure")) return init_token(value, TOK_PROCEDURE);
    if (equals_ignore_case(value, "call"))      return init_token(value, TOK_CALL);
    if (equals_ignore_case(value, "begin"))     return init_token(value, TOK_BEGIN);
    if (equals_ignore_case(value, "end"))       return init_token(value, TOK_END);
    if (equals_ignore_case(value, "if"))        return init_token(value, TOK_IF);
    if (equals_ignore_case(value, "then"))      return init_token(value, TOK_THEN);
    if (equals_ignore_case(value, "else"))      return init_token(value, TOK_ELSE);
    if (equals_ignore_case(value, "while"))     return init_token(value, TOK_WHILE);
    if (equals_ignore_case(value, "do"))        return init_token(value, TOK_DO);
    if (equals_ignore_case(value, "odd"))       return init_token(value, TOK_ODD);

    // Optional I/O extensions common in PL/0 implementations
    if (equals_ignore_case(value, "read"))  return init_token(value, TOK_QMARK);
    if (equals_ignore_case(value, "write")) return init_token(value, TOK_EMARK);

    return init_token(value, TOK_IDENT);
}


token_t *lexer_parse_number(lexer_T *lexer)
{
    char *value = calloc(1, sizeof(char));

    while (isdigit(lexer->c))
    {
        value = realloc(value, (strlen(value) + 2) * sizeof(char));
        strcat(value, (char[]){lexer->c, 0});
        lexer_advance(lexer);
    }

    return init_token(value, TOK_NUMBER);
}



