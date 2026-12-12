#include "lex.h"


int main()
{
    const char *program =
        "const max = 100;\n"
        "var arg, ret;\n"
        "procedure isprime;\n"
        "begin\n"
        "  if odd arg then ret := 1;\n"
        "  while arg <= max do ! arg\n"
        "end;\n"
        "begin\n"
        "  ? arg;\n"
        "  call isprime\n"
        "end.\n";

    Lexer lex = { .src = program, .pos = 0, .line = 1 };
    Token tok;
    do {
        tok = next_token(&lex);
        printf("Line %-2d | Token %-2d | '%s'\n", tok.line, tok.type, tok.lexeme);
    } while (tok.type != TOK_EOF && tok.type != TOK_ERROR);

    return 0;
}