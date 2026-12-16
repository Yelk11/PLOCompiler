#ifndef AST_H
#define AST_H

#include <stddef.h>







typedef enum {
    /* Top-level & Declarations */
    NODE_PROGRAM,
    NODE_BLOCK,
    NODE_CONST_DECL,
    NODE_VAR_DECL,
    NODE_PROC_DECL,

    /* Statements */
    NODE_ASSIGN,      /* ident := expr */
    NODE_CALL,        /* call ident */
    NODE_BEGIN,       /* begin stmt; stmt end */
    NODE_IF,          /* if cond then stmt */
    NODE_WHILE,       /* while cond do stmt */
    NODE_READ,        /* ? ident (standard PL/0 extension) */
    NODE_WRITE,       /* ! expr  (standard PL/0 extension) */

    /* Conditions & Expressions */
    NODE_ODD,         /* odd expr */
    NODE_RELOP,       /* expr (= | # | < | <= | > | >=) expr */
    NODE_UNARY,       /* (+ | -) expr */
    NODE_BINOP,       /* expr (+ | - | * | /) expr */
    NODE_IDENT,       /* variable or constant reference */
    NODE_NUMBER,      /* integer literal */

    NODE_EMPTY
} NodeKind;

typedef enum {
    OP_ADD, OP_SUB, OP_MUL, OP_DIV,               /* Arithmetic */
    OP_EQ, OP_NEQ, OP_LT, OP_LTE, OP_GT, OP_GTE   /* Relational */
} Operator;

typedef struct ast_t {
    NodeKind kind;
    int line;               /* Source line number for error reporting */
    struct ast_t *next;   /* Linked-list pointer for blocks, decls, and stmts */

    union {
        /* NODE_PROGRAM */
        struct {
            struct ast_t *block;
        } program;

        /* NODE_BLOCK */
        struct {
            struct ast_t *consts; /* Linked list of NODE_CONST_DECL */
            struct ast_t *vars;   /* Linked list of NODE_VAR_DECL */
            struct ast_t *procs;  /* Linked list of NODE_PROC_DECL */
            struct ast_t *stmt;   /* Single statement (often NODE_BEGIN) */
        } block;

        /* NODE_CONST_DECL: const name = value; */
        struct {
            char *name;
            int value;
        } const_decl;

        /* NODE_VAR_DECL: var name; */
        struct {
            char *name;
        } var_decl;

        /* NODE_PROC_DECL: procedure name; block; */
        struct {
            char *name;
            struct ast_t *block;
        } proc_decl;

        /* NODE_ASSIGN: name := expr */
        struct {
            char *name;
            struct ast_t *expr;
        } assign;

        /* NODE_CALL: call name */
        struct {
            char *name;
        } call;

        /* NODE_BEGIN: begin stmts end */
        struct {
            struct ast_t *stmts;  /* Linked list of statements via ->next */
        } begin_stmt;

        /* NODE_IF: if cond then then_stmt [else else_stmt] */
        struct {
            struct ast_t *cond;
            struct ast_t *then_stmt;
            struct ast_t *else_stmt;
        } if_stmt;

        /* NODE_WHILE: while cond do body */
        struct {
            struct ast_t *cond;
            struct ast_t *body;
        } while_stmt;

        /* NODE_READ: ? name */
        struct {
            char *name;
        } read_stmt;

        /* NODE_WRITE: ! expr */
        struct {
            struct ast_t *expr;
        } write_stmt;

        /* NODE_ODD: odd expr */
        struct {
            struct ast_t *expr;
        } odd;

        /* NODE_UNARY: -expr */
        struct {
            Operator op;
            struct ast_t *expr;
        } unary;

        /* NODE_BINOP & NODE_RELOP: left op right */
        struct {
            Operator op;
            struct ast_t *left;
            struct ast_t *right;
        } binop;

        /* NODE_IDENT */
        struct {
            char *name;
        } ident;

        /* NODE_NUMBER */
        struct {
            int value;
        } number;
    };
} ast_t;



ast_t *ast_new(NodeKind kind, int line);
ast_t *ast_make_num(int value, int line);
ast_t *ast_make_ident(const char *name, int line);
ast_t *ast_make_binop(NodeKind kind, Operator op, ast_t *left, ast_t *right, int line);
void ast_append(ast_t **head, ast_t **tail, ast_t *node);
void ast_free(ast_t *node);
void ast_print(const ast_t *node, int indent);


#endif