#ifndef STUDENT_H
#define STUDENT_H

/*
 * student.h - Student record definition and database operations
 */

#define MAX_NAME    64
#define MAX_GRADE    4
#define MAX_STUDENTS 200

/* ── One student record ────────────────────────────────────────── */
typedef struct {
    char name[MAX_NAME];
    int  age;
    char grade[MAX_GRADE];   /* "A", "B", "C", "D", "F" */
    float marks;
} Student;

/* ── In-memory database ─────────────────────────────────────────── */
extern Student students[MAX_STUDENTS];
extern int     student_count;

/* ── Operations ─────────────────────────────────────────────────── */
void student_add(const char *name, int age, const char *grade, float marks);
void student_print_all(void);
void student_filter_grade(const char *grade);
void student_show_average(void);
void student_show_topper(void);
void student_show_summary(void);

#endif /* STUDENT_H */
