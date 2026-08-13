#ifndef LEXICAL_H
#define LEXICAL_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef enum
{
    success,
    failure,
    is_keyword,
    is_identifier,
    is_error
}Status;

#define MAX_NESTING 100

/* Structure storing all the required data */
typedef struct {
    char buffer[50];
    FILE *fptr;
    char *fname;
    char keywords[32][10];
    int keyword_count;
    char temp;
    int line_no;

    int brace_stack[MAX_NESTING];
    int brace_top;

    int paren_stack[MAX_NESTING];
    int paren_top;

    int bracket_stack[MAX_NESTING];
    int bracket_top;
}Lexical;

/* Function to load the keywords to the structure */
void keyword(Lexical *lexi);

/* Function to check for keyword and identifier */
Status check_keyword_identifier(Lexical *lexi);

/* Function to open the source file */
Status open_file(Lexical * lexi);

/* Fcuntion to read and validate the command line arguments */
Status read_and_validation(char * argv[], Lexical * lexi);

/* Main function to start analyses */
Status start_analysis(Lexical *lexi);

#endif
