%{
#include <stdio.h>
/* Declare global variables to keep count */
int pos_count = 0;
int neg_count = 0;
%}

%%

-[0-9]+(\.[0-9]+)?      { 
                            printf("%s is a NEGATIVE number\n", yytext); 
                            neg_count++; 
                        }

\+?[0-9]+(\.[0-9]+)?    { 
                            printf("%s is a POSITIVE number\n", yytext); 
                            pos_count++; 
                        }

[ \t\n]+                { /* Ignore spaces, tabs, and newlines */ }

.                       { /* Ignore any other text (letters, symbols, etc.) */ }

%%

int main(int argc, char **argv) {
    // Optional: Allow file input using the trick we just learned!
    if (argc > 1) {
        FILE *file = fopen(argv[1], "r");
        if (file) yyin = file;
    } else {
        printf("Enter numbers (Press Ctrl+D to stop):\n");
    }

    yylex(); // Start scanning

    // Print the final tallies after scanning is complete
    printf("\n--- Final Results ---\n");
    printf("Total Positive Numbers: %d\n", pos_count);
    printf("Total Negative Numbers: %d\n", neg_count);
    
    return 0;
}

int yywrap() {
    return 1; 
}
