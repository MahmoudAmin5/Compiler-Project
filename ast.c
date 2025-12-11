#include "ast.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static ASTNode* new_node(NodeType t) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = t;
    node->value = 0;
    node->name = NULL;
    node->op = NULL;
    node->left = NULL;
    node->right = NULL;
    node->next = NULL;
    return node;
}

ASTNode* make_number(int value) {
    ASTNode *n = new_node(NODE_NUM);
    n->value = value;
    return n;
}

ASTNode* make_identifier(char *name) {
    ASTNode *n = new_node(NODE_ID);
    n->name = strdup(name);
    return n;
}

ASTNode* make_binop(char *op, ASTNode *left, ASTNode *right) {
    ASTNode *n = new_node(NODE_BINOP);
    n->op = strdup(op);
    n->left = left;
    n->right = right;
    return n;
}

ASTNode* make_assign(char *name, ASTNode *expr) {
    ASTNode *n = new_node(NODE_ASSIGN);
    n->name = strdup(name);
    n->left = expr;
    return n;
}

ASTNode* make_decl(char *name) {
    ASTNode *n = new_node(NODE_DECL);
    n->name = strdup(name);
    return n;
}

ASTNode* make_print(ASTNode *expr) {
    ASTNode *n = new_node(NODE_PRINT);
    n->left = expr;
    return n;
}

ASTNode* make_if(ASTNode *cond, ASTNode *body) {
    ASTNode *n = new_node(NODE_IF);
    n->left = cond;
    n->right = body;
    return n;
}

ASTNode* make_while(ASTNode *cond, ASTNode *body) {
    ASTNode *n = new_node(NODE_WHILE);
    n->left = cond;
    n->right = body;
    return n;
}

ASTNode* append_stmt(ASTNode *list, ASTNode *stmt) {
    if (!list) return stmt;
    ASTNode *curr = list;
    while (curr->next)
        curr = curr->next;
    curr->next = stmt;
    return list;
}

/* Printing with indentation */
void print_ast(ASTNode *node, int indent, FILE *out) {
    if (!node) return;

    for (int i = 0; i < indent; i++)
        fprintf(out, "  ");

    switch (node->type) {
        case NODE_NUM:
            fprintf(out, "NUMBER(%d)\n", node->value);
            break;
        case NODE_ID:
            fprintf(out, "IDENTIFIER(%s)\n", node->name);
            break;
        case NODE_DECL:
            fprintf(out, "DECL(%s)\n", node->name);
            break;
        case NODE_ASSIGN:
            fprintf(out, "ASSIGN(%s)\n", node->name);
            print_ast(node->left, indent + 1, out);
            break;
        case NODE_PRINT:
            fprintf(out, "PRINT\n");
            print_ast(node->left, indent + 1, out);
            break;
        case NODE_BINOP:
            fprintf(out, "BINOP(%s)\n", node->op);
            print_ast(node->left, indent + 1, out);
            print_ast(node->right, indent + 1, out);
            break;
        case NODE_IF:
            fprintf(out, "IF\n");
            print_ast(node->left, indent + 1, out);
            print_ast(node->right, indent + 1, out);
            break;
        case NODE_WHILE:
            fprintf(out, "WHILE\n");
            print_ast(node->left, indent + 1, out);
            print_ast(node->right, indent + 1, out);
            break;
    }

    // print next statement
    if (node->next)
        print_ast(node->next, indent, out);
}
