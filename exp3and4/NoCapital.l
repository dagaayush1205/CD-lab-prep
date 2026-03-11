%{
#include<stdio.h>
int count=0;
%}

%%

[A-Z] {printf("%s is a capital letter\n", yytext);count++;}
. {printf("%s is not a capital letter\n", yytext);}

%%

int main(int argc, char **argv)
{
    FILE *file = fopen(argv[1], "r");

    yyin = file;

    yylex();
    printf("\nNumber of capital letters are: %d", count);
    return 0;
  }

  int yywrap(){
      return 1;
    }
