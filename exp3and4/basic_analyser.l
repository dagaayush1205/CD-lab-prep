%{
#include <stdio.h>
%}

%%

"if"|"else"|"while"|"int"|"float" {printf("%s is a KEYWORD\n",yytext);}

[a-zA-Z_][a-zA-Z0-9_]* {printf("%s is a IDENTIFIER\n", yytext);}

[0-9]+(\.[0-9]+)? {printf("%s is a NUMBER\n",yytext);}

"<"|">"|"<="|">="|"=="|"!=" {printf("%s is a RELATIONAL OPERATOR\n",yytext);}

"+"|"="|"-"|"%"|"/"|"*" {printf("%s is a OPERATOR\n", yytext);}

"{"|"}"|"("|")"|";" {printf("%s is something", yytext);}
[ \t\n]+ {}

. {printf("%s is not recognised\n", yytext);}

%%

int main(int argc, char **argv) {
    printf("Enter your code (Press Ctrl+D to stop):\n");
    FILE *file = fopen(argv[1],"r");
    yyin = file;
    yylex(); // This is the main FLEX function that starts the lexical analysis
    return 0;
}

int yywrap() {
    return 1; 
}
