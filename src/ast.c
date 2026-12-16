#include "ast.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static char *ast_strdup(const char *s) {
    if (!s) return NULL;
    size_t len = strlen(s) + 1;
    char *copy = malloc(len);
    if (!copy) {
        fprintf(stderr, "Fatal: Out of memory copying string\n");
        exit(EXIT_FAILURE);
    }
    return memcpy(copy, s, len);
}


ast_t *ast_new(NodeKind kind, int line) {
    ast_t *node = calloc(1, sizeof(ast_t));
    if (!node) {
        fprintf(stderr, "Fatal: Out of memory allocating AST node\n");
        exit(EXIT_FAILURE);
    }
    node->kind = kind;
    node->line = line;
    return node;
}


ast_t *ast_make_num(int value, int line) {
    ast_t *n = ast_new(NODE_NUMBER, line);
    n->number.value = value;
    return n;
}

ast_t *ast_make_ident(const char *name, int line) {
    ast_t *n = ast_new(NODE_IDENT, line);
    n->ident.name = strdup(name);
    return n;
}

ast_t *ast_make_binop(NodeKind kind, Operator op, ast_t *left, ast_t *right, int line) {
    ast_t *n = ast_new(kind, line); /* NODE_BINOP or NODE_RELOP */
    n->binop.op = op;
    n->binop.left = left;
    n->binop.right = right;
    return n;
}


void ast_append(ast_t **head, ast_t **tail, ast_t *node) {
    if (!node) return;
    if (*head == NULL) {
        *head = *tail = node;
    } else {
        (*tail)->next = node;
        *tail = node;
    }
}


void ast_print(const ast_t *node, int indent) {
    if (!node) return;

    for (int i = 0; i < indent; i++) printf("  ");

    switch (node->kind) {
        case NODE_PROGRAM:
            printf("Program\n");
            ast_print(node->program.block, indent + 1);
            break;
        case NODE_BLOCK:
            printf("Block\n");
            ast_print(node->block.consts, indent + 1);
            ast_print(node->block.vars, indent + 1);
            ast_print(node->block.procs, indent + 1);
            ast_print(node->block.stmt, indent + 1);
            break;
        case NODE_CONST_DECL:
            printf("Const %s = %d\n", node->const_decl.name, node->const_decl.value);
            break;
        case NODE_VAR_DECL:
            printf("Var %s\n", node->var_decl.name);
            break;
        case NODE_PROC_DECL:
            printf("Procedure %s\n", node->proc_decl.name);
            ast_print(node->proc_decl.block, indent + 1);
            break;
        case NODE_ASSIGN:
            printf("Assign %s :=\n", node->assign.name);
            ast_print(node->assign.expr, indent + 1);
            break;
        case NODE_BEGIN:
            printf("Begin\n");
            ast_print(node->begin_stmt.stmts, indent + 1);
            break;
        case NODE_BINOP:
        case NODE_RELOP:
            printf("Op (%d)\n", node->binop.op);
            ast_print(node->binop.left, indent + 1);
            ast_print(node->binop.right, indent + 1);
            break;
        case NODE_IDENT:
            printf("Ident (%s)\n", node->ident.name);
            break;
        case NODE_NUMBER:
            printf("Number (%d)\n", node->number.value);
            break;
        default:
            printf("Node (%d)\n", node->kind);
            break;
    }

    /* Automatically walk sibling nodes in declarations or statement sequences */
    if (node->next) {
        ast_print(node->next, indent);
    }
}


void ast_free(ast_t *node) {
    if (!node) return;

    /* Free sibling list first (or loop iteratively to avoid deep recursion) */
    ast_free(node->next);

    switch (node->kind) {
        case NODE_PROGRAM:
            ast_free(node->program.block);
            break;
        case NODE_BLOCK:
            ast_free(node->block.consts);
            ast_free(node->block.vars);
            ast_free(node->block.procs);
            ast_free(node->block.stmt);
            break;
        case NODE_CONST_DECL:
            free(node->const_decl.name);
            break;
        case NODE_VAR_DECL:
        case NODE_CALL:
        case NODE_READ:
        case NODE_IDENT:
            free(node->ident.name); /* All store a single char* in the same offset, or switch explicitly */
            break;
        case NODE_PROC_DECL:
            free(node->proc_decl.name);
            ast_free(node->proc_decl.block);
            break;
        case NODE_ASSIGN:
            free(node->assign.name);
            ast_free(node->assign.expr);
            break;
        case NODE_BEGIN:
            ast_free(node->begin_stmt.stmts);
            break;
        case NODE_IF:
            ast_free(node->if_stmt.cond);
            ast_free(node->if_stmt.then_stmt);
            break;
        case NODE_WHILE:
            ast_free(node->while_stmt.cond);
            ast_free(node->while_stmt.body);
            break;
        case NODE_WRITE:
        case NODE_ODD:
        case NODE_UNARY:
            ast_free(node->unary.expr);
            break;
        case NODE_BINOP:
        case NODE_RELOP:
            ast_free(node->binop.left);
            ast_free(node->binop.right);
            break;
        case NODE_NUMBER:
            break;
    }

    free(node);
}
