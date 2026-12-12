#include "lex.h"



/* 2D Transition Table: [Current State][Input CharClass] */
static const Rule fsm[ST_COUNT][CC_COUNT] = {
    [ST_START] = {
        [CC_WS]     = { ST_START,  true,  false },
        [CC_ALPHA]  = { ST_IDENT,  true,  true  },
        [CC_DIGIT]  = { ST_NUMBER, true,  true  },
        [CC_COLON]  = { ST_COLON,  true,  true  },
        [CC_EQ]     = { ST_DONE,   true,  true  },
        [CC_LT]     = { ST_LT,     true,  true  },
        [CC_GT]     = { ST_GT,     true,  true  },
        [CC_SINGLE] = { ST_DONE,   true,  true  },
        [CC_EOF]    = { ST_DONE,   false, false },
        [CC_OTHER]  = { ST_ERROR,  true,  true  },
    },
    [ST_IDENT] = {
        [CC_WS]     = { ST_DONE,   false, false },
        [CC_ALPHA]  = { ST_IDENT,  true,  true  },
        [CC_DIGIT]  = { ST_IDENT,  true,  true  },
        [CC_COLON]  = { ST_DONE,   false, false },
        [CC_EQ]     = { ST_DONE,   false, false },
        [CC_LT]     = { ST_DONE,   false, false },
        [CC_GT]     = { ST_DONE,   false, false },
        [CC_SINGLE] = { ST_DONE,   false, false },
        [CC_EOF]    = { ST_DONE,   false, false },
        [CC_OTHER]  = { ST_DONE,   false, false },
    },
    [ST_NUMBER] = {
        [CC_WS]     = { ST_DONE,   false, false },
        [CC_ALPHA]  = { ST_ERROR,  true,  true  }, /* Reject e.g. "123abc" */
        [CC_DIGIT]  = { ST_NUMBER, true,  true  },
        [CC_COLON]  = { ST_DONE,   false, false },
        [CC_EQ]     = { ST_DONE,   false, false },
        [CC_LT]     = { ST_DONE,   false, false },
        [CC_GT]     = { ST_DONE,   false, false },
        [CC_SINGLE] = { ST_DONE,   false, false },
        [CC_EOF]    = { ST_DONE,   false, false },
        [CC_OTHER]  = { ST_DONE,   false, false },
    },
    [ST_COLON] = {
        [CC_EQ]     = { ST_DONE,   true,  true  }, /* ':=' */
        [CC_WS]     = { ST_ERROR,  false, false }, /* Lone ':' is invalid in PL/0 */
        [CC_ALPHA]  = { ST_ERROR,  false, false },
        [CC_DIGIT]  = { ST_ERROR,  false, false },
        [CC_COLON]  = { ST_ERROR,  false, false },
        [CC_LT]     = { ST_ERROR,  false, false },
        [CC_GT]     = { ST_ERROR,  false, false },
        [CC_SINGLE] = { ST_ERROR,  false, false },
        [CC_EOF]    = { ST_ERROR,  false, false },
        [CC_OTHER]  = { ST_ERROR,  false, false },
    },
    [ST_LT] = {
        [CC_EQ]     = { ST_DONE,   true,  true  }, /* '<=' */
        [CC_WS]     = { ST_DONE,   false, false }, /* '<'  */
        [CC_ALPHA]  = { ST_DONE,   false, false },
        [CC_DIGIT]  = { ST_DONE,   false, false },
        [CC_COLON]  = { ST_DONE,   false, false },
        [CC_LT]     = { ST_DONE,   false, false },
        [CC_GT]     = { ST_DONE,   false, false },
        [CC_SINGLE] = { ST_DONE,   false, false },
        [CC_EOF]    = { ST_DONE,   false, false },
        [CC_OTHER]  = { ST_DONE,   false, false },
    },
    [ST_GT] = {
        [CC_EQ]     = { ST_DONE,   true,  true  }, /* '>=' */
        [CC_WS]     = { ST_DONE,   false, false }, /* '>'  */
        [CC_ALPHA]  = { ST_DONE,   false, false },
        [CC_DIGIT]  = { ST_DONE,   false, false },
        [CC_COLON]  = { ST_DONE,   false, false },
        [CC_LT]     = { ST_DONE,   false, false },
        [CC_GT]     = { ST_DONE,   false, false },
        [CC_SINGLE] = { ST_DONE,   false, false },
        [CC_EOF]    = { ST_DONE,   false, false },
        [CC_OTHER]  = { ST_DONE,   false, false },
    },
};

/* Keyword Lookup Table */
static const struct {
    const char *word;
    TokenType type;
} keywords[] = {
    { "const",     TOK_CONST     },
    { "var",       TOK_VAR       },
    { "procedure", TOK_PROCEDURE },
    { "call",      TOK_CALL      },
    { "begin",     TOK_BEGIN     },
    { "end",       TOK_END       },
    { "if",        TOK_IF        },
    { "then",      TOK_THEN      },
    { "while",     TOK_WHILE     },
    { "do",        TOK_DO        },
    { "odd",       TOK_ODD       },
};

/* Operator Lookup Table */
static const struct {
    const char *sym;
    TokenType type;
} operators[] = {
    { ":=", TOK_ASSIGN    },
    { "<=", TOK_LE        },
    { ">=", TOK_GE        },
    { "=",  TOK_EQ        },
    { "#",  TOK_NEQ       },
    { "<",  TOK_LT        },
    { ">",  TOK_GT        },
    { "+",  TOK_PLUS      },
    { "-",  TOK_MINUS     },
    { "*",  TOK_MUL       },
    { "/",  TOK_DIV       },
    { "(",  TOK_LPAREN    },
    { ")",  TOK_RPAREN    },
    { ",",  TOK_COMMA     },
    { ";",  TOK_SEMICOLON },
    { ".",  TOK_PERIOD    },
    { "?",  TOK_READ      },
    { "!",  TOK_WRITE     },
};


static CharClass classify(char c) {
    if (c == '\0') return CC_EOF;
    if (isspace((unsigned char)c)) return CC_WS;
    if (isalpha((unsigned char)c)) return CC_ALPHA;
    if (isdigit((unsigned char)c)) return CC_DIGIT;
    if (c == ':') return CC_COLON;
    if (c == '=') return CC_EQ;
    if (c == '<') return CC_LT;
    if (c == '>') return CC_GT;
    if (strchr("+-*/(),;.?#!", c) != NULL) return CC_SINGLE;
    return CC_OTHER;
}

static TokenType resolve_token_type(State prev_state, const char *lexeme) {
    if (lexeme[0] == '\0') return TOK_EOF;

    if (prev_state == ST_IDENT) {
        size_t n = sizeof(keywords) / sizeof(keywords[0]);
        for (size_t i = 0; i < n; i++) {
            if (strcmp(lexeme, keywords[i].word) == 0) {
                return keywords[i].type;
            }
        }
        return TOK_IDENT;
    }

    if (prev_state == ST_NUMBER) {
        return TOK_NUMBER;
    }

    size_t m = sizeof(operators) / sizeof(operators[0]);
    for (size_t i = 0; i < m; i++) {
        if (strcmp(lexeme, operators[i].sym) == 0) {
            return operators[i].type;
        }
    }

    return TOK_ERROR;
}

Token next_token(Lexer *lex) {
    Token tok = { .type = TOK_ERROR, .lexeme = {0}, .value = 0, .line = lex->line };
    State state = ST_START;
    State prev_state = ST_START;
    size_t len = 0;

    while (state != ST_DONE && state != ST_ERROR) {
        char c = lex->src[lex->pos];
        CharClass cc = classify(c);
        Rule rule = fsm[state][cc];

        if (state == ST_START && cc != CC_WS) {
            tok.line = lex->line;
        }

        if (rule.append && len + 1 < sizeof(tok.lexeme)) {
            tok.lexeme[len++] = c;
            tok.lexeme[len] = '\0';
        }

        if (rule.consume) {
            if (c == '\n') lex->line++;
            lex->pos++;
        }

        prev_state = state;
        state = rule.next;
    }

    if (state == ST_ERROR) {
        tok.type = TOK_ERROR;
        return tok;
    }

    tok.type = resolve_token_type(prev_state, tok.lexeme);
    if (tok.type == TOK_NUMBER) {
        tok.value = atoi(tok.lexeme);
    }
    return tok;
}

