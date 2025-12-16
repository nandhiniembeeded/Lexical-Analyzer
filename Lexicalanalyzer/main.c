#include<stdio.h>
#include<string.h>
#include<stdlib.h>

void tokenize(FILE *fp);
void checkNumberError(char *num);
void checkUnbalanced(int open, int close, char sym);

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        printf("Error: Cannot open file %s\n", argv[1]);
        return 1;
    }

    printf("Tokens from file: %s\n\n", argv[1]);
    tokenize(fp);
    fclose(fp);

    printf("\n✅ No lexical errors found. Program terminated successfully.\n");
    return 0;
}
