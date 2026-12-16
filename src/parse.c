#include "parse.h"
#include <stdbool.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
/*
PL0 EBNF Grammar: 

program    = block "." .
block      = [ "const" ident "=" number {"," ident "=" number} ";"]
             [ "var" ident {"," ident} ";"]
             { "procedure" ident ";" block ";" } statement .
statement  = [ ident ":=" expression
             | "call" ident
             | "?" ident
             | "!" expression
             | "begin" statement {";" statement } "end"
             | "if" condition "then" statement
             | "while" condition "do" statement ] .
condition  = "odd" expression

             | expression ("="|"#"|"<"|"<="|">"|">=") expression .
expression = [ "+"|"-"] term { ("+"|"-") term} .
term       = factor {("*"|"/") factor} .
factor     = ident | number | "(" expression ")" .
*/

ast_t* parse(lexer_T* lex)
{
    return program(lex);
}

void expect(lexer_T* lex, int tok)
{
    if (!accept(lex, tok))
    {
        char message[128];
        snprintf(message, sizeof(message), "expected %s", tok_to_string(tok));
        error(lex, message);
    }
}

int accept(lexer_T* lex, int tok)
{
    if (!lex)
    {
        error(lex, "accept called with a null lexer");
        return false;
    }

    lexer_T saved_lexer = *lex;
    token_t* next_tok = lexer_next_token(lex);
    if (!next_tok)
    {
        *lex = saved_lexer;
        error(lex,"lexer failed to produce a token");
        return false;
    }

    bool matches = (int)next_tok->type == tok;
    if (!matches)
    {
        *lex = saved_lexer;
    }

    free(next_tok->value);
    free(next_tok);
    return matches;
}

void error(lexer_T* lex, char* msg)
{
    fprintf(stderr, "Parse error: %s\n", msg ? msg : "unknown error");
    printf("char %c col %d line %d\n", lex->src[lex->i + 1], lex->col, lex->line);
    exit(EXIT_FAILURE);
}

static void free_token(token_t* tok)
{
    if (tok)
    {
        free(tok->value);
        free(tok);
    }
}

static token_t* take_token(lexer_T* lex, int expected, char* message)
{
    token_t* tok = lexer_next_token(lex);
    if (!tok || (int)tok->type != expected || !tok->value)
    {
        free_token(tok);
        error(lex, message);
        return NULL;
    }
    return tok;
}

static char* take_identifier(lexer_T* lex)
{
    token_t* tok = take_token(lex, TOK_IDENT, "expected identifier");
    if (!tok)
    {
        return NULL;
    }

    char* name = tok->value;
    tok->value = NULL;
    free(tok);
    return name;
}

static int token_to_integer(token_t* tok)
{
    if (!tok || tok->type != TOK_NUMBER || !tok->value)
    {
        free_token(tok);
        printf("expected number\n");
        return 0;
    }

    errno = 0;
    char* end = NULL;
    long value = strtol(tok->value, &end, 10);
    if (errno == ERANGE || end == tok->value || *end != '\0' ||
        value < INT_MIN || value > INT_MAX)
    {
        free_token(tok);
        printf("integer literal is outside the supported range\n");
        return 0;
    }

    free_token(tok);
    return (int)value;
}

static void append_statement(ast_t** head, ast_t** tail, ast_t* stmt)
{
    if (!stmt)
    {
        return;
    }
    if (stmt->kind == NODE_EMPTY)
    {
        ast_free(stmt);
        return;
    }
    ast_append(head, tail, stmt);
}

ast_t* program(lexer_T* lex)
{
    if (!lex)
    {
        error(lex,"program called with a null lexer");
    }

    ast_t* ast = ast_new(NODE_PROGRAM, lex->line);
    ast->program.block = block(lex);
    if (!ast->program.block)
    {
        error(lex,"expected a block");
    }

    expect(lex, TOK_PERIOD);
    expect(lex, TOK_EOF);

    return ast;
}

ast_t* block(lexer_T* lex)
{
    if (!lex)
    {
        error(lex,"block called with a null lexer");
    }

    ast_t* ast = ast_new(NODE_BLOCK, lex->line);
    ast_t* const_tail = NULL;

    //[ "const" ident "=" number {"," ident "=" number} ";"]
    if (accept(lex, TOK_CONST))
    {
        do
        {
            token_t* ident = lexer_next_token(lex);
            if (!ident || ident->type != TOK_IDENT || !ident->value)
            {
                if (ident)
                {
                    free(ident->value);
                    free(ident);
                }
                error(lex,"expected identifier in const declaration");
            }

            expect(lex, TOK_EQL);

            token_t* number = lexer_next_token(lex);
            if (!number || number->type != TOK_NUMBER || !number->value)
            {
                if (number)
                {
                    free(number->value);
                    free(number);
                }
                free(ident->value);
                free(ident);
                error(lex,"expected number in const declaration");
            }

            errno = 0;
            char* end = NULL;
            long value = strtol(number->value, &end, 10);
            if (errno == ERANGE || end == number->value || *end != '\0' ||
                value < INT_MIN || value > INT_MAX)
            {
                free(number->value);
                free(number);
                free(ident->value);
                free(ident);
                error(lex,"constant value is outside the supported integer range");
            }

            ast_t* decl = ast_new(NODE_CONST_DECL, lex->line);
            decl->const_decl.name = ident->value;
            decl->const_decl.value = (int)value;
            ident->value = NULL;
            free(ident);
            free(number->value);
            free(number);

            ast_append(&ast->block.consts, &const_tail, decl);
        } while (accept(lex, TOK_COMMA));

        expect(lex, TOK_SEMICOLON);
    }

    //[ "var" ident {"," ident} ";"]
    if (accept(lex, TOK_VAR))
    {
        ast_t* var_tail = NULL;
        do
        {
            token_t* tok = lexer_next_token(lex);
            if (!tok || tok->type != TOK_IDENT || !tok->value)
            {
                if (tok)
                {
                    free(tok->value);
                    free(tok);
                }
                error(lex,"expected identifier in variable declaration");
            }

            ast_t* decl = ast_new(NODE_VAR_DECL, lex->line);
            decl->var_decl.name = tok->value;
            tok->value = NULL;
            free(tok);

            ast_append(&ast->block.vars, &var_tail, decl);
        } while (accept(lex, TOK_COMMA));

        expect(lex, TOK_SEMICOLON);
    }

    ast_t* proc_tail = NULL;
    while (accept(lex, TOK_PROCEDURE))
    {
        ast_t* proc = ast_new(NODE_PROC_DECL, lex->line);
        proc->proc_decl.name = take_identifier(lex);
        expect(lex, TOK_SEMICOLON);
        proc->proc_decl.block = block(lex);
        expect(lex, TOK_SEMICOLON);

        ast_append(&ast->block.procs, &proc_tail, proc);
    }

    ast->block.stmt = statement(lex);
    return ast;
}

ast_t* statement(lexer_T* lex)
{
    if (!lex)
    {
        error(lex,"statement called with a null lexer");
    }

    lexer_T saved_lexer = *lex;
    token_t* tok = lexer_next_token(lex);
    if (!tok)
    {
        error(lex,"lexer failed to produce a token");
    }

    int line = lex->line;
    switch (tok->type)
    {
        case TOK_IDENT:
        {
            ast_t* stmt = ast_new(NODE_ASSIGN, line);
            stmt->assign.name = tok->value;
            tok->value = NULL;
            free_token(tok);
            expect(lex, TOK_BECOMES);
            stmt->assign.expr = expression(lex);
            return stmt;
        }
        case TOK_CALL:
        {
            free_token(tok);
            ast_t* stmt = ast_new(NODE_CALL, line);
            stmt->call.name = take_identifier(lex);
            return stmt;
        }
        case TOK_QMARK:
        {
            free_token(tok);
            ast_t* stmt = ast_new(NODE_READ, line);
            stmt->read_stmt.name = take_identifier(lex);
            return stmt;
        }
        case TOK_EMARK:
        {
            free_token(tok);
            ast_t* stmt = ast_new(NODE_WRITE, line);
            stmt->write_stmt.expr = expression(lex);
            return stmt;
        }
        case TOK_BEGIN:
        {
            free_token(tok);
            ast_t* stmt = ast_new(NODE_BEGIN, line);
            ast_t* head = NULL;
            ast_t* tail = NULL;

            append_statement(&head, &tail, statement(lex));
            while (accept(lex, TOK_SEMICOLON))
            {
                append_statement(&head, &tail, statement(lex));
            }
            expect(lex, TOK_END);
            stmt->begin_stmt.stmts = head;
            return stmt;
        }
        case TOK_IF:
        {
            free_token(tok);
            ast_t* stmt = ast_new(NODE_IF, line);
            stmt->if_stmt.cond = condition(lex);
            expect(lex, TOK_THEN);
            stmt->if_stmt.then_stmt = statement(lex);
            return stmt;
        }
        case TOK_WHILE:
        {
            free_token(tok);
            ast_t* stmt = ast_new(NODE_WHILE, line);
            stmt->while_stmt.cond = condition(lex);
            expect(lex, TOK_DO);
            stmt->while_stmt.body = statement(lex);
            return stmt;
        }
        case TOK_SEMICOLON:
        case TOK_END:
        case TOK_PERIOD:
        case TOK_EOF:
            *lex = saved_lexer;
            free_token(tok);
            return ast_new(NODE_EMPTY, line);
        default:
            *lex = saved_lexer;
            free_token(tok);
            error(lex,"expected statement");
            return NULL;
    }
}

ast_t* condition(lexer_T* lex)
{
    if (!lex)
    {
        error(lex,"condition called with a null lexer");
    }

    int line = lex->line;
    if (accept(lex, TOK_ODD))
    {
        ast_t* cond = ast_new(NODE_ODD, line);
        cond->odd.expr = expression(lex);
        return cond;
    }

    ast_t* left = expression(lex);
    token_t* op_tok = lexer_next_token(lex);
    if (!op_tok)
    {
        error(lex,"lexer failed to produce a relational operator");
    }

    Operator op;
    switch (op_tok->type)
    {
        case TOK_EQL: op = OP_EQ; break;
        case TOK_NEQ: op = OP_NEQ; break;
        case TOK_LSS: op = OP_LT; break;
        case TOK_LEQ: op = OP_LTE; break;
        case TOK_GTR: op = OP_GT; break;
        case TOK_GEQ: op = OP_GTE; break;
        default:
            free_token(op_tok);
            error(lex,"expected relational operator");
            return NULL;
    }
    free_token(op_tok);

    return ast_make_binop(NODE_RELOP, op, left, expression(lex), line);
}

ast_t* expression(lexer_T* lex)
{
    if (!lex)
    {
        error(lex,"expression called with a null lexer");
    }

    int line = lex->line;
    Operator unary_op = OP_ADD;
    bool has_unary_op = false;
    if (accept(lex, TOK_PLUS))
    {
        has_unary_op = true;
    }
    else if (accept(lex, TOK_MINUS))
    {
        unary_op = OP_SUB;
        has_unary_op = true;
    }

    ast_t* expr = term(lex);
    if (has_unary_op)
    {
        ast_t* unary = ast_new(NODE_UNARY, line);
        unary->unary.op = unary_op;
        unary->unary.expr = expr;
        expr = unary;
    }

    for (;;)
    {
        Operator op;
        if (accept(lex, TOK_PLUS))
        {
            op = OP_ADD;
        }
        else if (accept(lex, TOK_MINUS))
        {
            op = OP_SUB;
        }
        else
        {
            break;
        }

        expr = ast_make_binop(NODE_BINOP, op, expr, term(lex), line);
    }
    return expr;
}

ast_t* term(lexer_T* lex)
{
    if (!lex)
    {
        error(lex,"term called with a null lexer");
    }

    int line = lex->line;
    ast_t* result = factor(lex);
    for (;;)
    {
        Operator op;
        if (accept(lex, TOK_MULT))
        {
            op = OP_MUL;
        }
        else if (accept(lex, TOK_SLASH))
        {
            op = OP_DIV;
        }
        else
        {
            break;
        }

        result = ast_make_binop(NODE_BINOP, op, result, factor(lex), line);
    }
    return result;
}

ast_t* factor(lexer_T* lex)
{
    if (!lex)
    {
        error(lex,"factor called with a null lexer");
    }

    lexer_T saved_lexer = *lex;
    token_t* tok = lexer_next_token(lex);
    if (!tok)
    {
        error(lex,"lexer failed to produce a factor");
    }

    int line = lex->line;
    if (tok->type == TOK_IDENT)
    {
        ast_t* ident = ast_new(NODE_IDENT, line);
        ident->ident.name = tok->value;
        tok->value = NULL;
        free_token(tok);
        return ident;
    }
    if (tok->type == TOK_NUMBER)
    {
        ast_t* number = ast_new(NODE_NUMBER, line);
        number->number.value = token_to_integer(tok);
        return number;
    }
    if (tok->type == TOK_LPAREN)
    {
        free_token(tok);
        ast_t* expr = expression(lex);
        expect(lex, TOK_RPAREN);
        return expr;
    }

    *lex = saved_lexer;
    free_token(tok);
    error(lex,"expected identifier, number, or parenthesized expression");
    return NULL;
}

