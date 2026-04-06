
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

//Global
Student students[MAX_STUDENTS];
int     student_count = 0;

void student_add(const char *name, int age, const char *grade, float marks) {
    if (student_count >= MAX_STUDENTS) {
        fprintf(stderr, "Warning: Maximum student limit reached (%d)\n", MAX_STUDENTS);
        return;
    }
    Student *s = &students[student_count++];
    strncpy(s->name,  name,  MAX_NAME  - 1);
    strncpy(s->grade, grade, MAX_GRADE - 1);
    s->name[MAX_NAME - 1]   = '\0';
    s->grade[MAX_GRADE - 1] = '\0';
    s->age   = age;
    s->marks = marks;
}

static void print_border(void) {
    printf("+----------------------+-----+-------+--------+\n");
}

void student_print_all(void) {
    if (student_count == 0) {
        printf("  No records found.\n");
        return;
    }
    print_border();
    printf("| %-20s | %-3s | %-5s | %-6s |\n", "Name", "Age", "Grade", "Marks");
    print_border();
    for (int i = 0; i < student_count; i++) {
        printf("| %-20s | %-3d | %-5s | %-6.2f |\n",
               students[i].name,
               students[i].age,
               students[i].grade,
               students[i].marks);
    }
    print_border();
    printf("  Total records: %d\n\n", student_count);
}

void student_filter_grade(const char *grade) {
    int found = 0;
    printf("\n  Students with grade '%s':\n", grade);
    print_border();
    printf("| %-20s | %-3s | %-5s | %-6s |\n", "Name", "Age", "Grade", "Marks");
    print_border();
    for (int i = 0; i < student_count; i++) {
        if (strcmp(students[i].grade, grade) == 0) {
            printf("| %-20s | %-3d | %-5s | %-6.2f |\n",
                   students[i].name,
                   students[i].age,
                   students[i].grade,
                   students[i].marks);
            found++;
        }
    }
    print_border();
    if (found == 0)
        printf("  No students found with grade '%s'.\n", grade);
    else
        printf("  Found: %d student(s)\n", found);
    printf("\n");
}

void student_show_average(void) {
    if (student_count == 0) { printf("  No records.\n"); return; }
    float total = 0;
    for (int i = 0; i < student_count; i++) total += students[i].marks;
    printf("  Average Marks : %.2f\n", total / student_count);
}

void student_show_topper(void) {
    if (student_count == 0) { printf("  No records.\n"); return; }
    int top = 0;
    for (int i = 1; i < student_count; i++)
        if (students[i].marks > students[top].marks) top = i;
    printf("  Topper        : %s (%.2f marks, Grade %s)\n",
           students[top].name, students[top].marks, students[top].grade);
}

void student_show_summary(void) {
    if (student_count == 0) { printf("  No records.\n"); return; }

    float total = 0, highest = students[0].marks, lowest = students[0].marks;
    int   grade_count[5] = {0};   /* A B C D F */

    for (int i = 0; i < student_count; i++) {
        total += students[i].marks;
        if (students[i].marks > highest) highest = students[i].marks;
        if (students[i].marks < lowest)  lowest  = students[i].marks;

        char g = students[i].grade[0];
        if      (g == 'A') grade_count[0]++;
        else if (g == 'B') grade_count[1]++;
        else if (g == 'C') grade_count[2]++;
        else if (g == 'D') grade_count[3]++;
        else if (g == 'F') grade_count[4]++;
    }

    printf("\n  ╔══════════════════════════════╗\n");
    printf("  ║        SUMMARY REPORT        ║\n");
    printf("  ╠══════════════════════════════╣\n");
    printf("  ║  Total Students : %-10d║\n", student_count);
    printf("  ║  Average Marks  : %-10.2f║\n", total / student_count);
    printf("  ║  Highest Marks  : %-10.2f║\n", highest);
    printf("  ║  Lowest Marks   : %-10.2f║\n", lowest);
    printf("  ╠══════════════════════════════╣\n");
    printf("  ║  Grade A : %-4d  Grade B : %-4d║\n", grade_count[0], grade_count[1]);
    printf("  ║  Grade C : %-4d  Grade D : %-4d║\n", grade_count[2], grade_count[3]);
    printf("  ║  Grade F : %-4d              ║\n", grade_count[4]);
    printf("  ╚══════════════════════════════╝\n\n");
}
