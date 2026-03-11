%{
#include <stdio.h>
#include <string.h> // Required for strcmp() and strcpy()

int count = 0;
char target_word[100]; // Array to store the word we want to find
%}

%%

[a-zA-Z]+   { 
                // yytext contains the current word found by Flex.
                // strcmp returns 0 if the two strings are exactly identical.
                if (strcmp(yytext, target_word) == 0) {
                    count++; 
                }
            }

.|\n        { /* Ignore spaces, punctuation, numbers, and newlines */ }

%%

int main(int argc, char **argv) {
    // We expect 3 arguments: ./a.out <word> <filename>
    if (argc != 3) {
        printf("Usage: ./a.out <word_to_find> <filename>\n");
        return 1;
    }

    // 1. Store the word the user wants to search for
    strcpy(target_word, argv[1]);

    // 2. Open the file the user specified
    FILE *file = fopen(argv[2], "r");
    if (!file) {
        printf("Error: Could not open file %s\n", argv[2]);
        return 1;
    }
    
    // 3. Point Flex to read from this file
    yyin = file;

    // 4. Start scanning!
    yylex();

    // 5. Print the final result
    printf("\nThe word '%s' appears %d times in the file.\n", target_word, count);
    
    return 0;
}

int yywrap() {
    return 1;
}
