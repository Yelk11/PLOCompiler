#ifndef PARSE_H
#define PARSE_H

#include "ast.h"
#include "lex.h"

void expect(lexer_T* lex, int tok);
int accept(lexer_T* lex, int tok);
void error(lexer_T* lex, char* msg);

ast_t* parse(lexer_T* lex);
ast_t* program(lexer_T* lex);
ast_t* block(lexer_T* lex);
ast_t* statement(lexer_T* lex);
ast_t* condition(lexer_T* lex);
ast_t* expression(lexer_T* lex);
ast_t* term(lexer_T* lex);
ast_t* factor(lexer_T* lex);



#endif