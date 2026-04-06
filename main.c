#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

extern int    yyparse(void);
extern FILE  *yyin;
extern int    parse_errors;

static void print_banner(void) {
    printf("\n");
    printf("  ╔════════════════════════════════════════╗\n");
    printf("  ║   Student Record CSV Parser  v1.0      ║\n");
    printf("  ║   Built with Flex + Bison              ║\n");
    printf("  ╚════════════════════════════════════════╝\n\n");
}

static void usage(const char *prog) {
    fprintf(stderr, "Usage:\n");
    fprintf(stderr, "  %s <file.csv>                  Parse and show all records\n", prog);
    fprintf(stderr, "  %s <file.csv> --summary        Show statistical summary\n", prog);
    fprintf(stderr, "  %s <file.csv> --grade <A/B/C>  Filter by grade\n", prog);
    fprintf(stderr, "  %s <file.csv> --all            Show records + summary + topper\n", prog);
    exit(1);
}

static void interactive_menu(void) {
    char choice[8];
    char grade[4];

    while (1) {
        printf("  ┌────────────────────────────────┐\n");
        printf("  │         MAIN MENU              │\n");
        printf("  ├────────────────────────────────┤\n");
        printf("  │  1. Show all records           │\n");
        printf("  │  2. Filter by grade            │\n");
        printf("  │  3. Show average marks         │\n");
        printf("  │  4. Show topper                │\n");
        printf("  │  5. Show full summary          │\n");
        printf("  │  6. Exit                       │\n");
        printf("  └────────────────────────────────┘\n");
        printf("  Enter choice: ");

        if (!fgets(choice, sizeof(choice), stdin)) break;
        int c = atoi(choice);

        printf("\n");
        switch (c) {
            case 1:
                printf("  === All Student Records ===\n\n");
                student_print_all();
                break;
            case 2:
                printf("  Enter grade (A/B/C/D/F): ");
                if (fgets(grade, sizeof(grade), stdin)) {
                    grade[strcspn(grade, "\n")] = '\0';  /* strip newline */
                    /* Convert to uppercase */
                    for (int i = 0; grade[i]; i++)
                        if (grade[i] >= 'a' && grade[i] <= 'z')
                            grade[i] -= 32;
                    student_filter_grade(grade);
                }
                break;
            case 3:
                printf("  === Average Marks ===\n");
                student_show_average();
                printf("\n");
                break;
            case 4:
                printf("  === Class Topper ===\n");
                student_show_topper();
                printf("\n");
                break;
            case 5:
                student_show_summary();
                break;
            case 6:
                printf("  Goodbye!\n\n");
                return;
            default:
                printf("  Invalid choice. Please enter 1-6.\n\n");
        }
    }
}

int main(int argc, char *argv[]) {
    print_banner();

    if (argc < 2) usage(argv[0]);

    // Open the CSV file 
    char *filename = argv[1];
    yyin = fopen(filename, "r");
    if (!yyin) {
        fprintf(stderr, "  Error: Cannot open file '%s'\n\n", filename);
        return 1;
    }

    printf("  Parsing: %s\n", filename);
    printf("  ----------------------------------------\n");

    /* Run the flex+bison parser — fills the students[] array */
    yyparse();
    fclose(yyin);

    /* Report parsing result */
    if (parse_errors > 0)
        printf("  Parsing complete with %d error(s).\n\n", parse_errors);
    else
        printf("  Parsing complete. No errors found.\n\n");

    printf("  Loaded %d student record(s).\n\n", student_count);

    if (argc >= 3) {
        if (strcmp(argv[2], "--summary") == 0) {
            student_show_summary();
        }
        else if (strcmp(argv[2], "--all") == 0) {
            printf("  === All Records ===\n\n");
            student_print_all();
            student_show_topper();
            student_show_summary();
        }
        else if (strcmp(argv[2], "--grade") == 0) {
            if (argc < 4) {
                fprintf(stderr, "  Error: --grade requires a grade argument (A/B/C/D/F)\n");
                return 1;
            }
            student_filter_grade(argv[3]);
        }
        else {
            fprintf(stderr, "  Unknown flag '%s'\n", argv[2]);
            usage(argv[0]);
        }
        return 0;
    }

    interactive_menu();

    return 0;
}
