%{
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int yylex();
int yyerror(const char *s);
#define YYSTYPE double
%}

%token NUMBER
%token SIN COS ASIN ACOS

%left '+'
%left '*'

%%

equation: expression '\n' {printf("Result: %f\n",$1);};

expression:
          expression '+' expression {$$ = $1 + $3;}
|         expression '*' expression {$$ = $1 * $3;}
|         SIN '(' expression ')' {$$ = sin($3);}
|         COS '(' expression ')' {$$ = cos($3);}
|         ACOS '(' expression ')' {$$ = acos($3);}
|         ASIN '(' expression ')' {$$ = asin($3);}
|         NUMBER {$$ = $1;}
;

%%
int yyerror(const char *s){
    printf("error");
}
int main(){
printf("Enter arithmatic operation like: SIN(1) + 2 * 3)\n");
yyparse();
return 0;
}
