%{
#include "parser.h"
#include <string.h>
#include <stdlib.h>

void yyerror(const char *s);
%}

ID      [A-Za-z_][A-Za-z0-9_]*
NUM     [0-9]+
WS      [ \t\r\n]+

%%

"int"           { return INT; }
"print"         { return PRINT; }
"if"            { return IF; }
"while"         { return WHILE; }

{ID}            { yylval.id = strdup(yytext); return IDENTIFIER; }
{NUM}           { yylval.num = atoi(yytext); return NUMBER; }

"="             { return ASSIGN; }
";"             { return SEMI; }
"("             { return LPAREN; }
")"             { return RPAREN; }
"{"             { return LBRACE; }
"}"             { return RBRACE; }
"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return MUL; }
"/"             { return DIV; }

{WS}            { /* ignore */ }

.               { yyerror("Unknown character"); }

%%

int yywrap() { return 1; }
