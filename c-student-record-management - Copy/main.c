/*
 * Student Record Management System
 * --------------------------------
 * A menu-driven C program to add, view, search, update and delete student
 * records, calculate total marks / percentage, and save everything to a
 * binary file (students.dat) so data survives between runs.
 *
 * Concepts: structures, arrays, functions, loops, if-else / switch,
 *           pointers, file handling, safe input handling.
 *
 * Compile:  gcc -Wall -Wextra -o student main.c
 * Run:      ./student        (Windows: student.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define SUBJECTS     5
#define NAME_LEN     50
#define DATA_FILE    "students.dat"

/* Structure: one student's details */
typedef struct {
    int  roll;
    char name[NAME_LEN];
    int  marks[SUBJECTS];          /* each subject out of 100 */
} Student;

/* Array: stores multiple records in memory */
static Student students[MAX_STUDENTS];
static int count = 0;

static const char *subject_names[SUBJECTS] = {
    "Maths", "Physics", "Chemistry", "English", "Computer Science"
};

/* ---------- safe input helpers (no scanf, so no buffer overflows) ---------- */

static void read_line(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    if (fgets(buf, (int)size, stdin) == NULL) {      /* EOF: exit cleanly */
        printf("\nInput closed. Exiting.\n");
        exit(0);
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {                                         /* line was too long: discard the rest */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}

/* Keeps asking until the user enters an integer within [min, max]. */
static int read_int(const char *prompt, int min, int max) {
    char buf[32], *end;
    for (;;) {
        read_line(prompt, buf, sizeof buf);
        long v = strtol(buf, &end, 10);
        if (end != buf && *end == '\0' && v >= min && v <= max)
            return (int)v;
        printf("  Invalid input. Enter a number between %d and %d.\n", min, max);
    }
}

static void read_name(char *dest) {
    for (;;) {
        read_line("Name: ", dest, NAME_LEN);
        if (dest[0] != '\0') return;
        printf("  Name cannot be empty.\n");
    }
}

/* ---------- calculations ---------- */

static int calc_total(const Student *s) {
    int total = 0;
    for (int i = 0; i < SUBJECTS; i++) total += s->marks[i];
    return total;
}

static float calc_percentage(const Student *s) {
    return (float)calc_total(s) / SUBJECTS;
}

static char grade_for(float pct) {
    if (pct >= 90) return 'A';
    if (pct >= 75) return 'B';
    if (pct >= 60) return 'C';
    if (pct >= 40) return 'D';
    return 'F';
}

static int has_failed(const Student *s) {
    for (int i = 0; i < SUBJECTS; i++)
        if (s->marks[i] < 35) return 1;
    return 0;
}

/* ---------- file handling ---------- */

static void save_records(void) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        printf("  Error: could not open %s for writing.\n", DATA_FILE);
        return;
    }
    fwrite(&count, sizeof count, 1, fp);
    fwrite(students, sizeof(Student), (size_t)count, fp);
    fclose(fp);
}

static void load_records(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) return;                          /* first run: no file yet */

    int n = 0;
    if (fread(&n, sizeof n, 1, fp) == 1 && n >= 0 && n <= MAX_STUDENTS) {
        size_t read = fread(students, sizeof(Student), (size_t)n, fp);
        count = (int)read;
        for (int i = 0; i < count; i++)              /* defend against a corrupted file */
            students[i].name[NAME_LEN - 1] = '\0';
    }
    fclose(fp);
}

/* ---------- pointer-based lookup ---------- */

/* Returns a pointer to the matching student, or NULL if not found. */
static Student *find_student(int roll) {
    for (Student *p = students; p < students + count; p++)
        if (p->roll == roll) return p;
    return NULL;
}

/* ---------- display helpers ---------- */

static void print_header(void) {
    printf("\n%-6s %-22s %-7s %-11s %-6s %s\n",
           "Roll", "Name", "Total", "Percentage", "Grade", "Result");
    printf("--------------------------------------------------------------------\n");
}

static void print_row(const Student *s) {
    float pct = calc_percentage(s);
    char pct_text[16];
    snprintf(pct_text, sizeof pct_text, "%.2f%%", pct);
    printf("%-6d %-22s %-7d %-11s %-6c %s\n",
           s->roll, s->name, calc_total(s), pct_text, grade_for(pct),
           has_failed(s) ? "FAIL" : "PASS");
}

static void print_details(const Student *s) {
    printf("\nRoll No : %d\nName    : %s\n", s->roll, s->name);
    for (int i = 0; i < SUBJECTS; i++)
        printf("  %-18s: %d\n", subject_names[i], s->marks[i]);
    float pct = calc_percentage(s);
    printf("Total      : %d / %d\nPercentage : %.2f%%\nGrade      : %c\nResult     : %s\n",
           calc_total(s), SUBJECTS * 100, pct, grade_for(pct), has_failed(s) ? "FAIL" : "PASS");
}

static void read_marks(Student *s) {
    for (int i = 0; i < SUBJECTS; i++) {
        char prompt[64];
        snprintf(prompt, sizeof prompt, "Marks in %s (0-100): ", subject_names[i]);
        s->marks[i] = read_int(prompt, 0, 100);
    }
}

/* ---------- main operations ---------- */

static void add_student(void) {
    if (count >= MAX_STUDENTS) {
        printf("  Storage full (%d students).\n", MAX_STUDENTS);
        return;
    }
    int roll = read_int("Roll number: ", 1, 999999);
    if (find_student(roll) != NULL) {
        printf("  A student with roll number %d already exists.\n", roll);
        return;
    }
    Student *s = &students[count];
    memset(s, 0, sizeof *s);
    s->roll = roll;
    read_name(s->name);
    read_marks(s);
    count++;
    save_records();
    printf("  Student added and saved.\n");
}

static void display_all(void) {
    if (count == 0) { printf("  No records found.\n"); return; }
    print_header();
    for (int i = 0; i < count; i++) print_row(&students[i]);
    printf("\nTotal students: %d\n", count);
}

static void search_student(void) {
    int roll = read_int("Enter roll number to search: ", 1, 999999);
    Student *s = find_student(roll);
    if (s == NULL) printf("  No student found with roll number %d.\n", roll);
    else print_details(s);
}

static void update_student(void) {
    int roll = read_int("Enter roll number to update: ", 1, 999999);
    Student *s = find_student(roll);
    if (s == NULL) { printf("  No student found with roll number %d.\n", roll); return; }

    print_details(s);
    printf("\n1. Update name\n2. Update all marks\n3. Update one subject\n");
    int choice = read_int("Choice: ", 1, 3);

    if (choice == 1) {
        read_name(s->name);
    } else if (choice == 2) {
        read_marks(s);
    } else {
        for (int i = 0; i < SUBJECTS; i++) printf("  %d. %s\n", i + 1, subject_names[i]);
        int sub = read_int("Subject number: ", 1, SUBJECTS) - 1;
        s->marks[sub] = read_int("New marks (0-100): ", 0, 100);
    }
    save_records();
    printf("  Record updated and saved.\n");
}

static void delete_student(void) {
    int roll = read_int("Enter roll number to delete: ", 1, 999999);
    Student *s = find_student(roll);
    if (s == NULL) { printf("  No student found with roll number %d.\n", roll); return; }

    char ans[8];
    printf("Delete %s (roll %d)?\n", s->name, s->roll);
    read_line("Type y to confirm: ", ans, sizeof ans);
    if (ans[0] != 'y' && ans[0] != 'Y') { printf("  Cancelled.\n"); return; }

    /* shift remaining records one place left using pointers */
    for (Student *p = s; p < students + count - 1; p++) *p = *(p + 1);
    count--;
    save_records();
    printf("  Record deleted.\n");
}

static void show_result(void) {
    if (count == 0) { printf("  No records found.\n"); return; }
    int roll = read_int("Roll number (0 = class summary): ", 0, 999999);

    if (roll != 0) {
        Student *s = find_student(roll);
        if (s == NULL) printf("  No student found with roll number %d.\n", roll);
        else print_details(s);
        return;
    }

    /* class summary: average and topper */
    float sum = 0;
    const Student *topper = &students[0];
    for (int i = 0; i < count; i++) {
        sum += calc_percentage(&students[i]);
        if (calc_total(&students[i]) > calc_total(topper)) topper = &students[i];
    }
    printf("\nClass average : %.2f%%\n", sum / count);
    printf("Topper        : %s (roll %d) with %d marks (%.2f%%)\n",
           topper->name, topper->roll, calc_total(topper), calc_percentage(topper));
}

/* ---------- main menu ---------- */

int main(void) {
    load_records();
    printf("=== Student Record Management System ===\n");
    printf("Loaded %d record(s) from %s\n", count, DATA_FILE);

    for (;;) {
        printf("\n1. Add student\n2. Display all students\n3. Search by roll number\n"
               "4. Update student\n5. Delete student\n6. Total marks & percentage\n7. Exit\n");
        int choice = read_int("Enter choice: ", 1, 7);

        if      (choice == 1) add_student();
        else if (choice == 2) display_all();
        else if (choice == 3) search_student();
        else if (choice == 4) update_student();
        else if (choice == 5) delete_student();
        else if (choice == 6) show_result();
        else { printf("Goodbye!\n"); break; }
    }
    return 0;
}
