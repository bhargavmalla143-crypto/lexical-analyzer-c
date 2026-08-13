/*
Name: Malla.Surya Bhargav
																																	   Description:  ***** LEXICAL ANALYZER *****                                                                                                                              -> This project is about developing a lexical analyzer (lexer) for the C programming language.                                                              -> It scans an input C source file and converts the sequence of characters into meaningful tokens.                                                          -> It can identify and categorize each token as a Keyword, Identifier, Operator, Number (integer/float), Character literal, String literal, or Special symbol.
			-> It can handle comments (single-line and multi-line) and ignore whitespace.
			-> It can detect invalid or unrecognized tokens and report lexical errors.
			-> It can display the complete token stream with token type and lexeme information.
			-> The program is implemented using file handling, strings, pointers, structures, and finite automata logic in C.
*/

#include "lexical.h"

/* Function to open the source file  */
Status open_file(Lexical *lexi)
{
	lexi->fptr = fopen(lexi->fname, "r");
	/* Error handling */
	if (lexi->fptr == NULL)
	{
		printf("Error : File not found!!!\n");
		return failure;
	}
	return success;
}

/* Function to read and validate the command line arguments */
Status read_and_validation(char *argv[], Lexical *lexi)
{
	char *extn = strstr(argv[1], ".");
	if (extn != NULL && (strcmp(extn, ".c") == 0))
	{
		/* Assigning the file name */
		lexi->fname = argv[1];
		return success;
	}
	else
		return failure;
}

/* Function to load the keywords to the structure */
void keyword(Lexical *lexi)
{
	char key_words[32][10] = {"auto", "break", "case", "char", "const", "continue", "default", "do",
							  "double", "else", "enum", "extern", "float", "for", "goto", "if",
							  "int", "long", "register", "return", "short", "signed", "sizeof", "static",
							  "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while"};
	for (int i = 0; i < lexi->keyword_count; i++)
		strcpy(lexi->keywords[i], key_words[i]);
}

/* Function to check if the variable is keyword or identifier */
Status check_keyword_identifier(Lexical *lexi)
{
	for (int i = 0; i < lexi->keyword_count; i++)
	{
		if (strcmp(lexi->keywords[i], lexi->buffer) == 0)
			return is_keyword;
	}
	return is_identifier;
}

/* Main Logical function for Lexical analysis */
Status start_analysis(Lexical *lexi)
{
	/* Assigning values for the line  */
	lexi->line_no = 1;
	lexi->brace_top = -1;
	lexi->paren_top = -1;
	lexi->bracket_top = -1;
	char ch, single_quote = '\'', double_quote = '\"';
	int j = 0;
	if ((open_file(lexi)) != success)
		return failure;

	while ((ch = fgetc(lexi->fptr)) != EOF)
	{
		// Skip header
		if (ch == '#')
		{
			while (ch != '\n' && ch != EOF)
			{
				ch = fgetc(lexi->fptr);
			}
			if (ch == '\n')
				lexi->line_no++;
			continue; // Skip to the next line
		}
		// to count number of lines
		if (ch == '\n')
		{
			lexi->line_no++;
			continue;
		}

		// if keyword or identifier
		if (isalpha(ch))
		{
			lexi->buffer[j++] = ch;
			while (isalnum(ch = fgetc(lexi->fptr)))
			{
				lexi->buffer[j++] = ch;
			}
			lexi->buffer[j] = '\0';
			j = 0;
			fseek(lexi->fptr, -1, SEEK_CUR); // Backtrack one character
			if (check_keyword_identifier(lexi) == is_keyword)
				printf("Keyword\t\t:\t%s\n", lexi->buffer);
			else
				printf("Identifier\t:\t%s\n", lexi->buffer);

			continue;
		}
		else if (ch == '_') // invalid identifier start
		{
			int start_line = lexi->line_no;
			lexi->buffer[j++] = ch;
			ch = fgetc(lexi->fptr);

			while (isalnum(ch) || ch == '_')
			{
				lexi->buffer[j++] = ch;
				ch = fgetc(lexi->fptr);
			}
			lexi->buffer[j] = '\0';
			j = 0;
			fseek(lexi->fptr, -1, SEEK_CUR);

			printf("Error\t\t:\tIdentifier cannot start with '_' → \"%s\" at line %d\n",
				   lexi->buffer, start_line);
			return failure;
		}
		// if digit
		else if (isdigit(ch))
		{
			// Checking for hexadecimal (0x), octal (0), or binary (0b)
			if (ch == '0')
			{
				lexi->buffer[j++] = ch;
				char second_ch = fgetc(lexi->fptr);
				if (second_ch == 'x' || second_ch == 'X') // Hexadecimal number
				{
					lexi->buffer[j++] = second_ch;
					ch = fgetc(lexi->fptr);
					if (isxdigit(ch))
					{
						lexi->buffer[j++] = ch;
						while (isxdigit(ch = fgetc(lexi->fptr)))
							lexi->buffer[j++] = ch;
						lexi->buffer[j++] = '\0';
						if (ch != ' ' && ch != ',' && ch != ';')
						{
							printf("Numeric const\t:\tError: Invalid Hexadecimal Number\n");
							return failure;
						}
						else
						{
							printf("Numeric const\t:\t%s\n", lexi->buffer);
						}
					}
				}
				else if (second_ch == 'b' || second_ch == 'B') // Binary nubers
				{
					lexi->buffer[j++] = second_ch;
					ch = fgetc(lexi->fptr);
					if (ch == '0' || ch == '1')
					{
						lexi->buffer[j++] = ch;
						ch = fgetc(lexi->fptr);
						lexi->buffer[j++] = ch;
						while (ch == '0' || ch == '1')
						{
							ch = fgetc(lexi->fptr);
							lexi->buffer[j++] = ch;
						}
						lexi->buffer[j++] = '\0';
						if (ch != ' ' && ch != ',' && ch != ';')
						{
							printf("Numeric const\t:\tError: Invalid Binary Number\n");
							return failure;
						}
						else
						{
							printf("Numeric const\t:\t%s\n", lexi->buffer);
						}
					}
				}
				else // Octal numbers
				{
					fseek(lexi->fptr, -1, SEEK_CUR);
					while (isdigit(ch = fgetc(lexi->fptr)))
					{
						if (ch >= '8')
						{
							printf("Numeric const\t:\tError: Invalid Octal Number\n");
							return failure;
						}
						lexi->buffer[j++] = ch;
					}
					lexi->buffer[j++] = '\0';
					if (ch != ' ' && ch != ',' && ch != ';')
					{
						printf("Numeric const\t:\tError: Invalid Octal number\n");
						return failure;
					}
					else
					{
						printf("Numeric const\t:\t%s\n", lexi->buffer);
					}
				}
			}
			// Float numbers
			else
			{
				int is_float = 0;
				lexi->buffer[j++] = ch;
				while (isdigit(ch = fgetc(lexi->fptr)))
					lexi->buffer[j++] = ch;
				if (ch == '.')
				{
					is_float = 1;
					lexi->buffer[j++] = ch;

					// Reading the fractional part of the number
					while (isdigit(ch = fgetc(lexi->fptr)))
						lexi->buffer[j++] = ch;
				}
				lexi->buffer[j++] = '\0';

				if (is_float == 0)
				{
					printf("Numeric const\t:\t%s\n", lexi->buffer);
					fseek(lexi->fptr, -1, SEEK_CUR);
					continue;
				}
				else
				{
					if (ch != ' ' && ch != ',' && ch != ';')
					{
						printf("Float const\t:\tError: Invalid Float Constant\n");
						return failure;
					}
					else
					{
						printf("Float const\t:\t%s\n", lexi->buffer);
					}
				}
			}

			// Detect invalid identifier like 1val, 23name, 9_temp
			int start_line = lexi->line_no;
			lexi->buffer[j++] = ch;
			char next_ch = fgetc(lexi->fptr);

			// If next character after digit is alphabet or underscore → invalid identifier
			if (isalpha(next_ch) || next_ch == '_')
			{
				while (isalnum(next_ch) || next_ch == '_')
				{
					lexi->buffer[j++] = next_ch;
					next_ch = fgetc(lexi->fptr);
				}
				lexi->buffer[j] = '\0';
				j = 0;
				fseek(lexi->fptr, -1, SEEK_CUR);

				printf("Error\t\t:\tIdentifier cannot start with a digit → \"%s\" at line %d\n",
					   lexi->buffer, start_line);
				return failure;
			}

			j = 0;
			fseek(lexi->fptr, -1, SEEK_CUR); // Backtrack one character
		}
		// if operator
		else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '=' || ch == '<' || ch == '>' || ch == '%' ||
				 ch == '&' || ch == '|' || ch == '^' || ch == '!' || ch == '~')
		{
			if (ch == '+')
			{
				lexi->buffer[j++] = ch;
				char next_ch = fgetc(lexi->fptr);
				if (next_ch == '+')
					lexi->buffer[j++] = next_ch;
				else
					fseek(lexi->fptr, -1, SEEK_CUR);
				lexi->buffer[j++] = '\0';
				printf("Operator\t:\t%s\n", lexi->buffer);
			}
			else if (ch == '/')
			{
				char next = fgetc(lexi->fptr);
				if (next == '/')
				{ // single line comment
					while (ch != '\n' && ch != EOF)
						ch = fgetc(lexi->fptr);
					if (ch == '\n')
						lexi->line_no++;
					continue;
				}
				else if (next == '*')
				{
					int closed = 0;
					char prev = 0;
					ch = fgetc(lexi->fptr);
					while ((ch = fgetc(lexi->fptr)) != EOF)
					{
						if (ch == '\n')
							(lexi->line_no)++;
						if (prev == '*' && ch == '/')
						{
							// closing "*/"
							closed = 1;
							break;
						}
						prev = ch;
					}

					// ERROR: comment closed unexpectedly OR never closed
					if (!closed)
					{
						printf("Error\t\t:\t Unclosed multi-line comment!!!");
						return failure;
					}

					continue;
				}
				else
				{
					fseek(lexi->fptr, -1, SEEK_CUR);
					printf("Operator\t:\t/\n");
				}
				j = 0;
			}
			else if (ch == '-')
			{
				lexi->buffer[j++] = ch;
				char next_ch = fgetc(lexi->fptr);
				if (next_ch == '-')
					lexi->buffer[j++] = next_ch;
				else
					fseek(lexi->fptr, -1, SEEK_CUR);
				lexi->buffer[j++] = '\0';
				printf("Operator\t:\t%s\n", lexi->buffer);
			}
			else
				printf("Operator\t:\t%c\n", ch);
			j = 0;
		}
		// If symbols
		else if (ch == ';' || ch == ',' || ch == '(' || ch == ')' || ch == '{' || ch == '}' || ch == '[' || ch == ']')
		{
			printf("Symbols\t\t:\t%c\n", ch);
			switch (ch)
			{
			case '{':
				lexi->brace_stack[++lexi->brace_top] = lexi->line_no;
				break;
			case '}':
				if (lexi->brace_top < 0)
				{
					printf("Error: Unmatched '}' at line %d\n", lexi->line_no);
					return failure;
				}
				lexi->brace_top--;
				break;

			case '(':
				lexi->paren_stack[++lexi->paren_top] = lexi->line_no;
				break;
			case ')':
				if (lexi->paren_top < 0)
				{
					printf("Error: Unmatched ')' at line %d\n", lexi->line_no);
					return failure;
				}
				lexi->paren_top--;
				break;

			case '[':
				lexi->bracket_stack[++lexi->bracket_top] = lexi->line_no;
				break;
			case ']':
				if (lexi->bracket_top < 0)
				{
					printf("Error: Unmatched ']' at line %d\n", lexi->line_no);
					return failure;
				}
				lexi->bracket_top--;
				break;
			}
		}
		// if character constant
		else if (ch == single_quote)
		{
			// 'A' this should be print as a character constant
			ch = fgetc(lexi->fptr);
			lexi->buffer[0] = ch;
			lexi->buffer[1] = '\0';
			char closing_quote = fgetc(lexi->fptr);
			if (closing_quote != single_quote)
			{
				printf("Character const\t:\tError: Unclosed character literal.\n");
				return failure;
			}
			else
				printf("Character const\t:\t%s\n", lexi->buffer);
		}
		// if literals
		else if (ch == double_quote)
		{
			// "Hello World" this should be print as a literal
			int closed = 0;
			ch = fgetc(lexi->fptr);
			while (ch != double_quote && ch != '\n' && ch != EOF)
			{
				lexi->buffer[j++] = ch;
				ch = fgetc(lexi->fptr);
			}
			if (ch == double_quote)
				closed = 1;
			lexi->buffer[j] = '\0';
			j = 0;
			if (closed)
				printf("String Literal\t:\t%s\n", lexi->buffer);
			else
			{
				printf("String Literal\t:\tError: Unclosed String literal at line %d\n", lexi->line_no);
				return failure;
			}
		}
		else if (isspace(ch))
			continue;
	}
	if (lexi->brace_top >= 0)
	{
		printf("Error: '{' opened at line %d is not closed\n", lexi->brace_stack[lexi->brace_top]);
		return failure;
	}
	if (lexi->paren_top >= 0)
	{
		printf("Error: '(' opened at line %d is not closed\n", lexi->paren_stack[lexi->paren_top]);
		return failure;
	}
	if (lexi->bracket_top >= 0)
	{
		printf("Error: '[' opened at line %d is not closed\n", lexi->bracket_stack[lexi->bracket_top]);
		return failure;
	}
	fclose(lexi->fptr);
	return success;
}
