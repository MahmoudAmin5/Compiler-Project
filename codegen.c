#include "codegen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int temp_counter = 1;
static int label_counter = 1;

static char* new_temp() {
    char *buf = malloc(10);
    sprintf(buf, "t%d", temp_counter++);
    return buf;
}

static char* new_label() {
    char *buf = malloc(10);
    sprintf(buf, "L%d", label_counter++);
    return buf;
}

// Forward declaration
static char* gen_expr(ASTNode *node, FILE *out);

static char* gen_expr(ASTNode *node, FILE *out) {
    if (!node) return NULL;

    switch (node->type) {
        case NODE_NUM: {
            char *buf = malloc(20);
            sprintf(buf, "%d", node->value);
            return buf;
        }

        case NODE_ID:
            return strdup(node->name);

        case NODE_BINOP: {
            char *left = gen_expr(node->left, out);
            char *right = gen_expr(node->right, out);
            char *t = new_temp();
            fprintf(out, "%s = %s %s %s\n", t, left, node->op, right);
            return t;
        }
    }
    return NULL;
}

static void gen_stmt(ASTNode *node, FILE *out) {
    if (!node) return;

    switch (node->type) {

        case NODE_DECL:
            // Declarations do not generate code
            break;

        case NODE_ASSIGN: {
            char *value = gen_expr(node->left, out);
            fprintf(out, "%s = %s\n", node->name, value);
            break;
        }

        case NODE_PRINT: {
            char *value = gen_expr(node->left, out);
            fprintf(out, "print %s\n", value);
            break;
        }

        case NODE_IF: {
            char *cond = gen_expr(node->left, out);
            char *Ltrue = new_label();
            char *Lend = new_label();

            fprintf(out, "if %s goto %s\n", cond, Ltrue);
            fprintf(out, "goto %s\n", Lend);
            fprintf(out, "%s:\n", Ltrue);

            gen_stmt(node->right, out);

            fprintf(out, "%s:\n", Lend);
            break;
        }

        case NODE_WHILE: {
            char *Lstart = new_label();
            char *Lcond = new_label();
            char *Lend = new_label();

            fprintf(out, "%s:\n", Lstart);

            char *cond = gen_expr(node->left, out);

            fprintf(out, "if %s goto %s\n", cond, Lcond);
            fprintf(out, "goto %s\n", Lend);

            fprintf(out, "%s:\n", Lcond);
            gen_stmt(node->right, out);

            fprintf(out, "goto %s\n", Lstart);
            fprintf(out, "%s:\n", Lend);

            break;
        }
    }

    // Move to next statement in the list
    if (node->next)
        gen_stmt(node->next, out);
}

void generate_code(ASTNode *root, FILE *out) {
    gen_stmt(root, out);
}
