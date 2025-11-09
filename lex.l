%{
#include <stdio.h>
#include <string.h>
%}

IDENTIFIER [a-zA-Z_][a-zA-Z0-9_]*
NUMBER     [0-9]+
OPERATOR   [+\-*/=<>!]

%%
{IDENTIFIER}  { printf("Identifier: %s\n", yytext); }
{NUMBER}      { printf("Number: %s\n", yytext); }
{OPERATOR}+   { printf("Operator: %s\n", yytext); }
[ \t\n]+      ; // Ignore spaces
.             { printf("Unknown: %s\n", yytext); }
%%

int main() {
    printf("Lexical Analysis Output:\n");
    yylex();
    return 0;
}
int yywrap() { return 1; }
