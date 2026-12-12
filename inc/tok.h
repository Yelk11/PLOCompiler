


typedef enum {
    TOK_EOF = 0,
    TOK_ERROR,
    /* Literals & Identifiers */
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
    TOK_ASSIGN,     /* := */
    TOK_EQ,         /* =  */
    TOK_NEQ,        /* #  */
    TOK_LT,         /* <  */
    TOK_LE,         /* <= */
    TOK_GT,         /* >  */
    TOK_GE,         /* >= */
    TOK_PLUS,       /* +  */
    TOK_MINUS,      /* -  */
    TOK_MUL,        /* *  */
    TOK_DIV,        /* /  */
    TOK_LPAREN,     /* (  */
    TOK_RPAREN,     /* )  */
    TOK_COMMA,      /* ,  */
    TOK_SEMICOLON,  /* ;  */
    TOK_PERIOD,     /* .  */
    TOK_READ,       /* ?  */
    TOK_WRITE       /* !  */
} TokenType;


typedef struct {
    TokenType type;
    char lexeme[64];
    int value;
    int line;
    int col;
} Token;