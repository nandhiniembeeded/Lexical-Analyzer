#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX 100

const char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do", "double",
    "else", "enum", "extern", "float", "for", "goto", "if", "int", "long", "register",
    "return", "short", "signed", "sizeof", "static", "struct", "switch", "typedef",
    "union", "unsigned", "void", "volatile", "while"
};
int num_keywords = 32;

int isKeyword(char *word)
{
    for (int i = 0; i < num_keywords; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

void checkNumberError(char *num)
{
    int dotCount = 0;
    int i = 0;

    // Hexadecimal check
    if (num[0] == '0' && (num[1] == 'x' || num[1] == 'X'))
    {
        for (i = 2; num[i] != '\0'; i++)
        {
            if (!isxdigit(num[i]))
            {
                printf("❌ Error: Invalid hexadecimal constant '%s'\n", num);
                exit(1);
            }
        }
        return;
    }

    // Octal check
    if (num[0] == '0' && num[1] != '\0' && num[1] != '.')
    {
        for (i = 1; num[i] != '\0'; i++)
        {
            if (num[i] < '0' || num[i] > '7')
            {
                printf("❌ Error: Invalid octal constant '%s'\n", num);
                exit(1);
            }
        }
        return;
    }

    // Floating / decimal number check
    for (i = 0; num[i] != '\0'; i++)
    {
        if (num[i] == '.')
        {
            dotCount++;
        }
            
        else if (!isdigit(num[i]))
        {
            printf("❌ Error: Invalid numeric constant '%s'\n", num);
            exit(1);
        }
    }

    if (dotCount > 1)
    {
        printf("dotcount %d\n",dotCount);
        printf("❌ Error: Invalid numeric constant '%s' (multiple dots)\n", num);
        exit(1);
    }
}

void checkUnbalanced(int open, int close, char sym)
{
    if (open != close)
    {
        printf("❌ Error: Unbalanced '%c'\n", sym);
        exit(1);
    }
}

void tokenize(FILE *fp)
{
    char ch, buffer[MAX];
    int i = 0;
    int openParen = 0, closeParen = 0, openBrace = 0, closeBrace = 0;
    int inString = 0, inChar = 0;
    char line[MAX];

    while (fgets(line, sizeof(line), fp))
    {
        // ✅ Skip preprocessor lines
        if (line[0] == '#')
            continue;

        for (int k = 0; line[k] != '\0'; k++)
        {
            ch = line[k];

            // Quote and bracket tracking
            if (ch == '"') inString = !inString;
            if (ch == '\'') inChar = !inChar;
            if (ch == '(') openParen++;
            if (ch == ')') closeParen++;
            if (ch == '{') openBrace++;
            if (ch == '}') closeBrace++;

            // ✅ Handle numbers
            if (isdigit(ch))
            {
                int j = 0;
                char num[100];

                while (isdigit(line[k]) || line[k] == '.')
                {
                    num[j++] = line[k++];
                }
                num[j] = '\0';
                k--; // step back one char

                checkNumberError(num);
                printf("Number: %s\n", num);
            }
            // ✅ Handle identifiers / keywords
            else if (isalpha(ch))
            {
                buffer[i++] = ch;
                while (isalnum(line[k + 1]) || line[k + 1] == '_')
                {
                    buffer[i++] = line[++k];
                }
                buffer[i] = '\0';
                i = 0;

                if (isKeyword(buffer))
                    printf("Keyword: %s\n", buffer);
                else
                    printf("Identifier: %s\n", buffer);
            }
            // ✅ Handle operators
            else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' ||
                     ch == '=' || ch == '<' || ch == '>')
            {
                printf("Operator: %c\n", ch);
            }
            // ✅ Handle special symbols
            else if (ch == ';' || ch == ',' || ch == '(' || ch == ')' ||
                     ch == '{' || ch == '}')
            {
                printf("Special symbol: %c\n", ch);
            }
        }
    }

    // Final validation checks
    if (inString)
    {
        printf("❌ Error: Unclosed double quote (\")\n");
        exit(1);
    }
    if (inChar)
    {
        printf("❌ Error: Unclosed single quote (')\n");
        exit(1);
    }

    checkUnbalanced(openParen, closeParen, '(');
    checkUnbalanced(openBrace, closeBrace, '{');
}
