%{
/*
 * lexer.l - Flex Lexer for Student CSV Parser
 *
 * Tokenizes a CSV file into:
 *   - Strings (quoted or unquoted)
 *   - Numbers (integers and floats)
 *   - COMMA, NEWLINE, HEADER tokens
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

int line_num = 1;

/* Strip surrounding whitespace from a string in-place */
static char *trim(char *s) {
    while (*s == ' ' || *s == '\t') s++;
    char *end = s + strlen(s) - 1;
    while (end > s && (*end == ' ' || *end == '\t' || *end == '\r')) end--;
    *(end + 1) = '\0';
    return s;
}
%}

%option noyywrap

/* ── Patterns ─────────────────────────────────────────────────── */
DIGIT       [0-9]
LETTER      [a-zA-Z]
WHITESPACE  [ \t]

%%

 /* ── Skip the header line (first line with column names) ─────── */
^[Nn]ame[^\n]*\n   {
                       line_num++;
                       return HEADER;
                   }

 /* ── Comma separator ─────────────────────────────────────────── */
","             { return COMMA; }

 /* ── Newline = end of record ─────────────────────────────────── */
\n              { line_num++; return NEWLINE; }
\r\n            { line_num++; return NEWLINE; }

 /* ── Float literal ───────────────────────────────────────────── */
{DIGIT}+"."{DIGIT}*  {
                         yylval.fval = atof(yytext);
                         return FLOAT_VAL;
                     }

 /* ── Integer literal ─────────────────────────────────────────── */
{DIGIT}+        {
                    yylval.ival = atoi(yytext);
                    return INT_VAL;
                }

 /* ── Quoted string: "Alice Smith" ───────────────────────────── */
\"[^\"]*\"      {
                    /* Remove the surrounding quotes */
                    yytext[yyleng - 1] = '\0';
                    yylval.sval = strdup(trim(yytext + 1));
                    return STRING_VAL;
                }

 /* ── Unquoted field: letters, spaces, dots ───────────────────── */
[a-zA-Z][a-zA-Z0-9 _.\-]*  {
                                yylval.sval = strdup(trim(yytext));
                                return STRING_VAL;
                            }

 /* ── Whitespace (skip spaces/tabs between tokens) ────────────── */
{WHITESPACE}+   { /* skip */ }

 /* ── Unknown character ───────────────────────────────────────── */
.               {
                    fprintf(stderr,
                        "Lexer Warning: Unexpected character '%s' at line %d\n",
                        yytext, line_num);
                }

%%
