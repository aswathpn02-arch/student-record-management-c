/*
 * Student Record Management System using File Handling
 * Course: 26GE005 Problem Solving Using C
 * Concepts: Functions, Structures, Pointers to Structures, Binary File Handling, Error Handling
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"
#define TEMP_FILE "temp.dat"
#define NAME_LEN  30
#define DEPT_LEN  15

typedef struct {
    int   rollNo;
    char  name[NAME_LEN];
    char  dept[DEPT_LEN];
    float marks[3];   /* Marks for 3 subjects */
} Student;

typedef struct {
    float total;
    float average;
    char  grade;
} Result;

/* ---------- Function Prototypes ---------- */
Result calculateResult(const float marks[3]);
int    rollExists(int rollNo);
void   addStudent(void);
void   displayAll(void);
void   searchStudent(void);
void   updateMarks(void);
void   deleteStudent(void);
void   printMarkSheet(const Student *s);

/* Calculates total, average, and grade from 3 subject marks */
Result calculateResult(const float marks[3])
{
    Result r;
    r.total   = marks[0] + marks[1] + marks[2];
    r.average = r.total / 3.0f;

    if (r.average >= 90.0f)
        r.grade = 'O';
    else if (r.average >= 80.0f)
        r.grade = 'A';
    else if (r.average >= 70.0f)
        r.grade = 'B';
    else if (r.average >= 60.0f)
        r.grade = 'C';
    else if (r.average >= 50.0f)
        r.grade = 'D';
    else
        r.grade = 'F';

    return r;
}

/* Returns 1 if roll number already exists in the file, else 0 */
int rollExists(int rollNo)
{
    Student s;
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL)
        return 0; /* File does not exist yet */

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* Adds a new student record to the binary file */
void addStudent(void)
{
    Student s;
    FILE *fp;
    int i;

    printf("Enter Roll Number   : ");
    scanf("%d", &s.rollNo);
    if (s.rollNo <= 0) {
        printf("Error: Roll number must be positive.\n");
        return;
    }
    if (rollExists(s.rollNo)) {
        printf("Error: Roll Number %d already exists.\n", s.rollNo);
        return;
    }

    printf("Enter Name (no spaces): ");
    scanf("%29s", s.name);
    printf("Enter Department      : ");
    scanf("%14s", s.dept);

    for (i = 0; i < 3; i++) {
        printf("Enter Marks for Subject %d (0-100): ", i + 1);
        scanf("%f", &s.marks[i]);
        if (s.marks[i] < 0.0f || s.marks[i] > 100.0f) {
            printf("Error: Marks must be between 0 and 100.\n");
            return;
        }
    }

    fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Error: Cannot open file for writing.\n");
        return;
    }
    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    printf("Student record added successfully.\n");
}

/* Displays all student records in a formatted table */
void displayAll(void)
{
    Student s;
    Result r;
    int count = 0;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("\n%-8s %-15s %-8s %8s %8s %6s\n",
           "RollNo", "Name", "Dept", "Total", "Average", "Grade");
    printf("-----------------------------------------------------------\n");
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        r = calculateResult(s.marks);
        printf("%-8d %-15s %-8s %8.2f %8.2f %6c\n",
               s.rollNo, s.name, s.dept, r.total, r.average, r.grade);
        count++;
    }
    fclose(fp);
    printf("-----------------------------------------------------------\n");
    printf("Total students: %d\n", count);
}

/* Prints a detailed mark sheet using a pointer to Student */
void printMarkSheet(const Student *s)
{
    Result r = calculateResult(s->marks);
    printf("\n------------- STUDENT MARK SHEET -------------\n");
    printf("Roll Number : %d\n", s->rollNo);
    printf("Name        : %s\n", s->name);
    printf("Department  : %s\n", s->dept);
    printf("Subject 1   : %6.2f\n", s->marks[0]);
    printf("Subject 2   : %6.2f\n", s->marks[1]);
    printf("Subject 3   : %6.2f\n", s->marks[2]);
    printf("Total       : %6.2f / 300.00\n", r.total);
    printf("Average     : %6.2f%%\n", r.average);
    printf("Grade       : %c\n", r.grade);
    printf("----------------------------------------------\n");
}

/* Searches for a student by Roll Number */
void searchStudent(void)
{
    Student s;
    int rollNo, found = 0;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("Enter Roll Number to search: ");
    scanf("%d", &rollNo);
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            printMarkSheet(&s);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found)
        printf("Student with Roll Number %d not found.\n", rollNo);
}

/* Updates marks of an existing student in-place using fseek() */
void updateMarks(void)
{
    Student s;
    int rollNo, i, found = 0;
    float newMarks[3];
    FILE *fp = fopen(FILE_NAME, "r+b");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("Enter Roll Number to update: ");
    scanf("%d", &rollNo);
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            for (i = 0; i < 3; i++) {
                printf("Enter new marks for Subject %d (0-100): ", i + 1);
                scanf("%f", &newMarks[i]);
                if (newMarks[i] < 0.0f || newMarks[i] > 100.0f) {
                    printf("Error: Marks must be between 0 and 100. Update cancelled.\n");
                    fclose(fp);
                    return;
                }
            }
            for (i = 0; i < 3; i++)
                s.marks[i] = newMarks[i];

            fseek(fp, -(long)sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);
            printf("Marks updated successfully.\n");
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found)
        printf("Student with Roll Number %d not found.\n", rollNo);
}

/* Deletes a student record using a temporary file */
void deleteStudent(void)
{
    Student s;
    int rollNo, found = 0;
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen(TEMP_FILE, "wb");

    if (fp == NULL || temp == NULL) {
        printf("Error: Unable to open file.\n");
        if (fp) fclose(fp);
        if (temp) fclose(temp);
        return;
    }

    printf("Enter Roll Number to delete: ");
    scanf("%d", &rollNo);
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            found = 1;
        } else {
            fwrite(&s, sizeof(Student), 1, temp);
        }
    }
    fclose(fp);
    fclose(temp);

    if (found) {
        remove(FILE_NAME);
        rename(TEMP_FILE, FILE_NAME);
        printf("Student record deleted successfully.\n");
    } else {
        remove(TEMP_FILE);
        printf("Student with Roll Number %d not found.\n", rollNo);
    }
}

int main(void)
{
    int choice;

    do {
        printf("\n===== STUDENT RECORD MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student / Mark Sheet\n");
        printf("4. Update Student Marks\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1: addStudent();    break;
            case 2: displayAll();    break;
            case 3: searchStudent(); break;
            case 4: updateMarks();   break;
            case 5: deleteStudent(); break;
            case 6: printf("Thank you.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);

    return 0;
}
