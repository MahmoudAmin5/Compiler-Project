#ifndef AST_H
#define AST_H
#include <stdio.h>

typedef enum {
    NODE_NUM,
    NODE_ID,
    NODE_BINOP,
    NODE_ASSIGN,
    NODE_DECL,
    NODE_PRINT,
    NODE_IF,
    NODE_WHILE,
    NODE_STMTLIST
} NodeType;

typedef struct ASTNode {
    NodeType type;

    int value;      // for numbers
    char *name;     // for identifiers
    char *op;       // for operators like + - * /

    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *next;  // for linked list of statements
} ASTNode;

/* Constructors */
ASTNode* make_number(int value);
ASTNode* make_identifier(char *name);
ASTNode* make_binop(char *op, ASTNode *left, ASTNode *right);
ASTNode* make_assign(char *name, ASTNode *expr);
ASTNode* make_decl(char *name);
ASTNode* make_print(ASTNode *expr);
ASTNode* make_if(ASTNode *cond, ASTNode *body);
ASTNode* make_while(ASTNode *cond, ASTNode *body);
ASTNode* append_stmt(ASTNode *list, ASTNode *stmt);

/* AST Printer */
void print_ast(ASTNode *node, int indent, FILE *out);

#endif
