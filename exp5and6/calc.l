%{
  #define YYSTYPE double
#include "calc.tab.h"
#include <stdio.h>
#include <stdlib.h>
%}

%%
[0-9]+(\.[0-9]+)? {
    yylval = atof(yytext);
    return NUMBER;
}
"SIN"|"sin" {return SIN;}
"COS"|"cos" {return COS;}

"ASIN"|"asin" {return ASIN;}
"ACOS"|"acos" {return ACOS;}
[+*()] {return yytext[0];}

[ \t] {}

\n {return '\n';}

. {printf("Invalid string %s\n",yytext);}

%%

int yywrap(){
    return 1;
  }
