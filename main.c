/*
Name: Malla.Surya Bhargav
Description:  ***** LEXICAL ANALYZER *****
		-> This project is about developing a lexical analyzer (lexer) for the C programming language.
		-> It scans an input C source file and converts the sequence of characters into meaningful tokens.
		-> It can identify and categorize each token as a Keyword, Identifier, Operator, Number (integer/float), Character literal, String literal, or Special symbol.
		-> It can handle comments (single-line and multi-line) and ignore whitespace.
		-> It can detect invalid or unrecognized tokens and report lexical errors.
		-> It can display the complete token stream with token type and lexeme information.
		-> The program is implemented using file handling, strings, pointers, structures, and finite automata logic in C.
*/

#include "lexical.h"

int main(int argc, char *argv[])
{
	Lexical lexi;
	lexi.keyword_count = 32;
	/* Assign keywords to a 2d array */
	keyword(&lexi);

	/* Checking for two arguments */
	if (argc == 2)
	{
		/* Validating the command line arguments */
		if (read_and_validation(argv, &lexi) == success)
		{
			printf("\n************************ LEXICAL ANAYSIS STARTED *************************\n\n");
			if (start_analysis(&lexi) == success)
			{
				printf("\n************************ LEXICAL ANAYSIS COMPLETED ***********************\n\n");
			}
			else
				printf("\n************************ LEXICAL ANAYSIS FAILED **************************\n\n");
		}
		else
			printf("Error : Input file sould be of '.c' extension!!!\n");
	}
	else
	{
		printf("Error : Invalid number of argument passed.\n");
		printf("Usage : ./a.out < filenanme.c >\n");
	}

	return 0;
}
