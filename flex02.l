%{
#include <stdio.h>
#include <string.h>

struct Symbol
{
    char lexeme[50];
    char type[20];
};

struct Symbol symbol_table[100];
int symbol_count = 0;

void add_symbol(char *s, char *type)
{
    for (int i = 0; i < symbol_count; i++)
    {
        if (strcmp(symbol_table[i].lexeme, s) == 0)
            return;
    }

    strcpy(symbol_table[symbol_count].lexeme, s);
    strcpy(symbol_table[symbol_count].type, type);
    symbol_count++;
}

void print_token(char *type, char *lexeme)
{
    printf("%-15s %-20s %d\n", type, lexeme, yylineno);
}
%}

%option noyywrap
%option yylineno

DIGIT       [0-9]
LETTER      [a-zA-Z_]
ID          {LETTER}({LETTER}|{DIGIT})*
NUMBER      {DIGIT}+(\.{DIGIT}+)?

%%

"//".* { }

\/\*([^*]|\*+[^*/])*\*+\/ { }

"int"|"float"|"char"|"double"|"if"|"else"|"for"|"while"|"do"|"return"|"break"|"continue"|"void"|"long"|"short"|"const" { print_token("KEYWORD", yytext); }

\"([^\"\\\n]|\\.)*\" { print_token("STRING", yytext); }

[0-9][a-zA-Z0-9_.]* {
    if (yytext[0] >= '0' && yytext[0] <= '9')
    {
        int dot = 0;
        int valid = 1;

        for (int i = 0; yytext[i] != '\0'; i++)
        {
            if (yytext[i] == '.')
            {
                dot++;

                if (dot > 1)
                    valid = 0;
            }
            else if (yytext[i] < '0' || yytext[i] > '9')
            {
                valid = 0;
            }
        }

        if (valid)
        {
            print_token("CONSTANT", yytext);
            add_symbol(yytext, "Constant");
        }
        else
        {
            print_token("INVALID", yytext);
        }
    }
}

{ID} {
    print_token("IDENTIFIER", yytext);
    add_symbol(yytext, "Identifier");
}

"=="|"!="|"<="|">="|"++"|"--"|"&&"|"||"|"="|"+"|"-"|"*"|"/"|"<"|">"|"%" {
    print_token("OPERATOR", yytext);
}

"("|")"|"{"|"}"|"["|"]"|";"|","|":" {
    print_token("DELIMITER", yytext);
}

[ \t\r]+ { }

\n { }

. { print_token("INVALID", yytext); }

%%

int main()
{
    printf("%-15s %-20s %s\n", "TOKEN", "LEXEME", "LINE");
    printf("----------------------------------------------------\n");

    yylex();

    printf("\nSymbol Table:\n");
    printf("----------------------------------------\n");
    printf("%-5s %-20s %-15s\n", "No.", "Lexeme", "Type");
    printf("----------------------------------------\n");

    for (int i = 0; i < symbol_count; i++)
    {
        printf("%-5d %-20s %-15s\n",
               i + 1,
               symbol_table[i].lexeme,
               symbol_table[i].type);
    }

    return 0;
}