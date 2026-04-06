%{
/*
 * parser.y - Bison Parser for Student CSV Parser
 *
 * Grammar:
 *   file     → header records
 *   records  → record | records record
 *   record   → name COMMA age COMMA grade COMMA marks NEWLINE
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

extern int  yylex(void);
extern int  line_num;
extern FILE *yyin;

/* Validation helpers */
static int valid_grade(const char *g);
static int valid_age(int age);
static int valid_marks(float m);

int parse_errors = 0;   /* Count of bad rows — reported at the end */

void yyerror(const char *msg) {
    fprintf(stderr, "  [Parse Error] Line %d: %s\n", line_num, msg);
    parse_errors++;
}
%}

/* ── Value types ─────────────────────────────────────────────────── */
%union {
    int   ival;
    float fval;
    char *sval;
}

/* ── Tokens from the lexer ───────────────────────────────────────── */
%token HEADER COMMA NEWLINE
%token <ival> INT_VAL
%token <fval> FLOAT_VAL
%token <sval> STRING_VAL

/* ── Rule types ──────────────────────────────────────────────────── */
%type <sval> name grade
%type <ival> age
%type <fval> marks

%%

/* ═══════════════════════════════════════════════════════════════════
 * Grammar Rules
 * ═══════════════════════════════════════════════════════════════════ */

/* A file = header line + one or more data rows */
file
    : HEADER records          { /* done */ }
    | records                 { /* no header present */ }
    ;

/* Multiple records */
records
    : record
    | records record
    ;

/* One record = name , age , grade , marks NEWLINE */
record
    : name COMMA age COMMA grade COMMA marks NEWLINE
        {
            /* ── Validate each field ─────────────────────────── */
            int ok = 1;

            if (!valid_age($3)) {
                fprintf(stderr,
                    "  [Validation Error] Line %d: Invalid age %d for '%s'"
                    " (must be 15–99)\n", line_num - 1, $3, $1);
                ok = 0; parse_errors++;
            }
            if (!valid_grade($5)) {
                fprintf(stderr,
                    "  [Validation Error] Line %d: Invalid grade '%s' for '%s'"
                    " (must be A/B/C/D/F)\n", line_num - 1, $5, $1);
                ok = 0; parse_errors++;
            }
            if (!valid_marks($7)) {
                fprintf(stderr,
                    "  [Validation Error] Line %d: Invalid marks %.2f for '%s'"
                    " (must be 0–100)\n", line_num - 1, $7, $1);
                ok = 0; parse_errors++;
            }

            if (ok) {
                student_add($1, $3, $5, $7);
            }

            free($1);
            free($5);
        }

    /* ── Error recovery: skip a bad line and continue ─────────── */
    | error NEWLINE
        {
            fprintf(stderr,
                "  [Skipped]  Line %d: Could not parse this row\n",
                line_num - 1);
            yyerrok;   /* Tell bison to reset error state */
        }
    ;

/* ── Field rules ────────────────────────────────────────────────── */

name  : STRING_VAL   { $$ = $1; } ;

age   : INT_VAL      { $$ = $1; }
      | FLOAT_VAL    { $$ = (int)$1; }   /* tolerate "20.0" */
      ;

grade : STRING_VAL   { $$ = $1; } ;

marks : FLOAT_VAL    { $$ = $1; }
      | INT_VAL      { $$ = (float)$1; }  /* tolerate "90" without decimal */
      ;

%%

/* ── Validation helpers ─────────────────────────────────────────── */

static int valid_grade(const char *g) {
    if (!g || strlen(g) != 1) return 0;
    char c = g[0];
    return (c=='A' || c=='B' || c=='C' || c=='D' || c=='F');
}

static int valid_age(int age) {
    return (age >= 15 && age <= 99);
}

static int valid_marks(float m) {
    return (m >= 0.0f && m <= 100.0f);
}
