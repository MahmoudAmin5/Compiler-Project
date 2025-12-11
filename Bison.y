%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "symtab.h"
void yyerror(const char *s);
int yylex();
ASTNode* root;
%}

%union {
    int num;
    char* id;
    ASTNode* node;
}

%token <id> IDENTIFIER
%token <num> NUMBER
%token INT PRINT IF WHILE
%token ASSIGN SEMI LPAREN RPAREN LBRACE RBRACE
%token PLUS MINUS MUL DIV

%type <node> program stmt stmtlist expr term factor

%%

program:
      stmtlist          { root = $1; }
;

stmtlist:
      /* empty */       { $$ = NULL; }
    | stmt stmtlist     { $$ = append_stmt($1, $2); }
;

stmt:
      INT IDENTIFIER SEMI
        { $$ = make_decl($2); }

    | IDENTIFIER ASSIGN expr SEMI
        { $$ = make_assign($1, $3); }

    | PRINT LPAREN expr RPAREN SEMI
        { $$ = make_print($3); }

    | IF LPAREN expr RPAREN LBRACE stmtlist RBRACE
        { $$ = make_if($3, $6); }

    | WHILE LPAREN expr RPAREN LBRACE stmtlist RBRACE
        { $$ = make_while($3, $6); }
;

expr:
      term
    | expr PLUS term     { $$ = make_binop("+", $1, $3); }
    | expr MINUS term    { $$ = make_binop("-", $1, $3); }
;

term:
      factor
    | term MUL factor    { $$ = make_binop("*", $1, $3); }
    | term DIV factor    { $$ = make_binop("/", $1, $3); }
;

factor:
      NUMBER             { $$ = make_number($1); }
    | IDENTIFIER         { $$ = make_identifier($1); }
    | LPAREN expr RPAREN { $$ = $2; }
;

%%

void yyerror(const char *s) {
    printf("Parser error: %s\n", s);
}
