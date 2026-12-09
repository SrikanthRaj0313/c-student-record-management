# Student Record Management System (C)

A menu-driven console application in C to manage student records. Data is saved
to a binary file (`students.dat`), so records are kept between runs.

## Features
1. Add student details (roll number, name, marks in 5 subjects)
2. Display all student records (total, percentage, grade, pass/fail)
3. Search student by roll number
4. Update student information (name, all marks, or one subject)
5. Delete student records (with confirmation)
6. Calculate total marks and percentage (for one student, or class average + topper)
7. Exit

## C concepts covered
| C concept | Usage |
|---|---|
| Structures | `Student` struct stores roll, name and marks |
| Arrays | `students[MAX_STUDENTS]` holds multiple records; `marks[SUBJECTS]` per student |
| Functions | One function per operation (`add_student`, `delete_student`, `calc_percentage`, ...) |
| Loops | Display records, read marks, shift records on delete, menu loop |
| If-else | Menu selection, grading, pass/fail checks |
| Pointers | `find_student()` returns a `Student *`; update and delete work through pointers |
| File handling | `fopen`, `fread`, `fwrite`, `fclose` with `students.dat` |

## Calculations
- Total = sum of 5 subject marks (out of 500)
- Percentage = total / 5
- Grade: A (>=90), B (>=75), C (>=60), D (>=40), F (<40)
- Result: FAIL if any subject is below 35, otherwise PASS

## Build and run
Requires a C compiler (GCC / MinGW).

    gcc -Wall -Wextra -o student main.c
    ./student                # Windows: .\student.exe

Windows (if gcc is missing): `winget install BrechtSanders.WinLibs.POSIX.UCRT`, then reopen the terminal.

## Safe input handling
Input is read with `fgets` and validated with `strtol` instead of `scanf`, so
overlong or non-numeric input cannot overflow a buffer or crash the program.
Duplicate roll numbers are rejected and marks must be between 0 and 100.

## Project structure
    c-student-record-management/
    ├── main.c          # complete source code
    ├── students.dat    # saved records (3 sample students included)
    └── README.md

## Sample students
| Roll | Name | Total | Percentage |
|---|---|---|---|
| 101 | Ravi Kumar | 436 | 87.20% |
| 102 | Anita Sharma | 260 | 52.00% (FAIL: Physics 30) |
| 103 | Suresh Reddy | 361 | 72.20% |

Delete `students.dat` to start with an empty database.

## Possible improvements
- Sort records by name or marks
- Export records to CSV
- Add a login/password for the admin
