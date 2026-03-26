#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 1000
#define SUBJECTS 3
#define FILE_NAME "students.txt"

typedef struct Student {
    int regNo;
    char name[50];
    float marks[SUBJECTS];
    float total;
    float average;
    char grade;
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0;

/* Function declarations */
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void calculateGrade(struct Student *s);
void saveToFile();
void loadFromFile();
void showTopper();
void classStatistics();
void gradeDistribution();

/* Utility declarations */
int findStudentIndexByRegNo(int regNo);
float inputValidMark(int subjectNumber);
int inputMenuChoice();
void clearInputBuffer();

/* Calculate total, average, and grade for a student */
void calculateGrade(struct Student *s) {
    int i;
    s->total = 0.0f;
    for (i = 0; i < SUBJECTS; i++) {
        s->total += s->marks[i];
    }
    s->average = s->total / SUBJECTS;

    if (s->average >= 75.0f) {
        s->grade = 'A';
    } else if (s->average >= 60.0f) {
        s->grade = 'B';
    } else if (s->average >= 40.0f) {
        s->grade = 'C';
    } else {
        s->grade = 'F';
    }
}

/* Find student index by registration number */
int findStudentIndexByRegNo(int regNo) {
    int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].regNo == regNo) {
            return i;
        }
    }
    return -1;
}

/* Read a valid mark between 0 and 100 */
float inputValidMark(int subjectNumber) {
    float mark;
    int scanResult;

    while (1) {
        printf("Enter marks for Subject %d (0-100): ", subjectNumber);
        scanResult = scanf("%f", &mark);
        if (scanResult != 1) {
            printf("Invalid input. Please enter a numeric value.\n");
            clearInputBuffer();
            continue;
        }
        if (mark < 0.0f || mark > 100.0f) {
            printf("Invalid marks. Must be between 0 and 100.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        return mark;
    }
}

/* Add a new student record */
void addStudent() {
    Student s;
    int i;

    if (studentCount >= MAX_STUDENTS) {
        printf("\nCannot add more students. Storage is full.\n");
        return;
    }

    printf("\n--- Add Student ---\n");

    printf("Enter Registration Number: ");
    if (scanf("%d", &s.regNo) != 1) {
        printf("Invalid registration number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (findStudentIndexByRegNo(s.regNo) != -1) {
        printf("A student with RegNo %d already exists.\n", s.regNo);
        return;
    }

    printf("Enter Name (single word): ");
    if (scanf("%49s", s.name) != 1) {
        printf("Invalid name input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    for (i = 0; i < SUBJECTS; i++) {
        s.marks[i] = inputValidMark(i + 1);
    }

    calculateGrade(&s);
    students[studentCount++] = s;

    saveToFile();
    printf("Student added successfully.\n");
}

/* Display all student records in table format */
void displayStudents() {
    int i;

    if (studentCount == 0) {
        printf("\nNo student records available.\n");
        return;
    }

    printf("\n================ Student Records ================\n");
    printf("%-8s %-15s %-8s %-8s %-8s %-10s %-10s %-6s\n",
           "RegNo", "Name", "Mark1", "Mark2", "Mark3", "Total", "Average", "Grade");
    printf("---------------------------------------------------------------\n");

    for (i = 0; i < studentCount; i++) {
        printf("%-8d %-15s %-8.2f %-8.2f %-8.2f %-10.2f %-10.2f %-6c\n",
               students[i].regNo,
               students[i].name,
               students[i].marks[0],
               students[i].marks[1],
               students[i].marks[2],
               students[i].total,
               students[i].average,
               students[i].grade);
    }
}

/* Search and display a student by registration number */
void searchStudent() {
    int regNo;
    int index;

    if (studentCount == 0) {
        printf("\nNo student records available.\n");
        return;
    }

    printf("\n--- Search Student ---\n");
    printf("Enter Registration Number to search: ");

    if (scanf("%d", &regNo) != 1) {
        printf("Invalid registration number input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    index = findStudentIndexByRegNo(regNo);
    if (index == -1) {
        printf("Student with RegNo %d not found.\n", regNo);
        return;
    }

    printf("\nRecord Found:\n");
    printf("RegNo   : %d\n", students[index].regNo);
    printf("Name    : %s\n", students[index].name);
    printf("Marks   : %.2f, %.2f, %.2f\n",
           students[index].marks[0],
           students[index].marks[1],
           students[index].marks[2]);
    printf("Total   : %.2f\n", students[index].total);
    printf("Average : %.2f\n", students[index].average);
    printf("Grade   : %c\n", students[index].grade);
}

/* Update marks of an existing student */
void updateStudent() {
    int regNo;
    int index;
    int i;

    if (studentCount == 0) {
        printf("\nNo student records available.\n");
        return;
    }

    printf("\n--- Update Student Marks ---\n");
    printf("Enter Registration Number to update: ");

    if (scanf("%d", &regNo) != 1) {
        printf("Invalid registration number input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    index = findStudentIndexByRegNo(regNo);
    if (index == -1) {
        printf("Student with RegNo %d not found.\n", regNo);
        return;
    }

    printf("Updating marks for %s (RegNo: %d)\n", students[index].name, students[index].regNo);

    for (i = 0; i < SUBJECTS; i++) {
        students[index].marks[i] = inputValidMark(i + 1);
    }

    calculateGrade(&students[index]);
    saveToFile();
    printf("Student marks updated successfully.\n");
}

/* Save all records to students.txt */
void saveToFile() {
    FILE *fp;
    int i;

    fp = fopen(FILE_NAME, "w");
    if (fp == NULL) {
        printf("Error opening file for writing: %s\n", FILE_NAME);
        return;
    }

    for (i = 0; i < studentCount; i++) {
        fprintf(fp, "%d %s %.2f %.2f %.2f %.2f %.2f %c\n",
                students[i].regNo,
                students[i].name,
                students[i].marks[0],
                students[i].marks[1],
                students[i].marks[2],
                students[i].total,
                students[i].average,
                students[i].grade);
    }

    fclose(fp);
}

/* Load all records from students.txt at program start */
void loadFromFile() {
    FILE *fp;
    Student s;

    fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        return;
    }

    studentCount = 0;
    while (studentCount < MAX_STUDENTS &&
           fscanf(fp, "%d %49s %f %f %f %f %f %c",
                  &s.regNo,
                  s.name,
                  &s.marks[0],
                  &s.marks[1],
                  &s.marks[2],
                  &s.total,
                  &s.average,
                  &s.grade) == 8) {
        students[studentCount++] = s;
    }

    fclose(fp);
}

/* Show topper(s) with highest total */
void showTopper() {
    int i;
    float highest;
    int found = 0;

    if (studentCount == 0) {
        printf("\nNo student records available.\n");
        return;
    }

    highest = students[0].total;
    for (i = 1; i < studentCount; i++) {
        if (students[i].total > highest) {
            highest = students[i].total;
        }
    }

    printf("\n--- Topper(s) ---\n");
    printf("Highest Total: %.2f\n", highest);
    printf("%-8s %-15s %-10s %-10s %-6s\n", "RegNo", "Name", "Total", "Average", "Grade");

    for (i = 0; i < studentCount; i++) {
        if (students[i].total == highest) {
            printf("%-8d %-15s %-10.2f %-10.2f %-6c\n",
                   students[i].regNo,
                   students[i].name,
                   students[i].total,
                   students[i].average,
                   students[i].grade);
            found = 1;
        }
    }

    if (!found) {
        printf("No topper found.\n");
    }
}

/* Show class average, highest total, and lowest total */
void classStatistics() {
    int i;
    float sumTotal = 0.0f;
    float highest;
    float lowest;

    if (studentCount == 0) {
        printf("\nNo student records available.\n");
        return;
    }

    highest = students[0].total;
    lowest = students[0].total;

    for (i = 0; i < studentCount; i++) {
        sumTotal += students[i].total;
        if (students[i].total > highest) {
            highest = students[i].total;
        }
        if (students[i].total < lowest) {
            lowest = students[i].total;
        }
    }

    printf("\n--- Class Statistics ---\n");
    printf("Class Average (Total): %.2f\n", sumTotal / studentCount);
    printf("Highest Total        : %.2f\n", highest);
    printf("Lowest Total         : %.2f\n", lowest);
}

/* Count and display number of students in each grade */
void gradeDistribution() {
    int i;
    int countA = 0;
    int countB = 0;
    int countC = 0;
    int countF = 0;

    if (studentCount == 0) {
        printf("\nNo student records available.\n");
        return;
    }

    for (i = 0; i < studentCount; i++) {
        if (students[i].grade == 'A') {
            countA++;
        } else if (students[i].grade == 'B') {
            countB++;
        } else if (students[i].grade == 'C') {
            countC++;
        } else {
            countF++;
        }
    }

    printf("\n--- Grade Distribution ---\n");
    printf("A    : %d\n", countA);
    printf("B    : %d\n", countB);
    printf("C    : %d\n", countC);
    printf("Fail : %d\n", countF);
}

/* Read menu choice safely and handle non-numeric input */
int inputMenuChoice() {
    char line[100];
    int choice;

    printf("\n1. Add Student\n");
    printf("2. Display All Students\n");
    printf("3. Search Student\n");
    printf("4. Update Student\n");
    printf("5. Show Topper\n");
    printf("6. Class Statistics\n");
    printf("7. Grade Distribution\n");
    printf("8. Exit\n");
    printf("Enter your choice: ");

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1;
    }

    if (sscanf(line, "%d", &choice) != 1) {
        return -1;
    }

    return choice;
}

/* Clear leftover input from stdin buffer */
void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int main() {
    int choice;

    loadFromFile();

    while (1) {
        printf("\n===========================================\n");
        printf(" Smart Student Performance Analyzer\n");
        printf("===========================================\n");

        choice = inputMenuChoice();

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                showTopper();
                break;
            case 6:
                classStatistics();
                break;
            case 7:
                gradeDistribution();
                break;
            case 8:
                saveToFile();
                printf("Exiting program. Data saved to %s\n", FILE_NAME);
                return 0;
            default:
                printf("Invalid choice. Please enter 1-8.\n");
                break;
        }
    }

    return 0;
}
