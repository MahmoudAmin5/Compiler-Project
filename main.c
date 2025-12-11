#include <stdio.h>
#include "ast.h"

extern ASTNode* root;
int yyparse();

int main() {
    yyparse();
    FILE *out = fopen("tree.txt", "w");
    print_ast(root, 0, out);
    fclose(out);
    return 0;
}
