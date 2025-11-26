#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_COURSES 5
#define NAME_LENGTH 50
#define REQUIRED_FEE 30000

// Global arrays
int studentIds[MAX_STUDENTS];
char studentNames[MAX_STUDENTS][NAME_LENGTH];
int feeStatus[MAX_STUDENTS]; // 1 = paid, 0 = unpaid
int amountPaid[MAX_STUDENTS]; // Stores actual fee amount paid
int courseRegistrations[MAX_STUDENTS][MAX_COURSES]; // 1 = registered

char courseList[MAX_COURSES][30] = {
    "Mathematics",
    "Physics",
    "Chemistry",
    "Biology",
    "Computer"
};

int totalStudents = 0;

// Function prototypes
int isIdTaken(int id);
int getStudentIndexById(int id);
void registerStudent();
void registerForSemester();
void registerForSupplementary();
void listRegisteredPerCourse();
void printAttendanceList();

int main() {
    int choice;

    while (1) {
        printf("\n===== Student Progression Menu =====\n");
        printf("1. Register New Student\n");
        printf("2. Register for Semester (based on fee payment)\n");
        printf("3. Register for Supplementary/Retake\n");
        printf("4. List Registered Students per Course\n");
        printf("5. Print Class Attendance List\n");
        printf("0. Exit\n");
        printf("Select option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: registerStudent(); break;
            case 2: registerForSemester(); break;
            case 3: registerForSupplementary(); break;
            case 4: listRegisteredPerCourse(); break;
            case 5: printAttendanceList(); break;
            case 0: return 0;
            default: printf("Invalid option!\n");
        }
    }

    return 0;
}

int isIdTaken(int id) {
    for (int i = 0; i < totalStudents; i++) {
        if (studentIds[i] == id) {
            return 1;
        }
    }
    return 0;
}

int getStudentIndexById(int id) {
    for (int i = 0; i < totalStudents; i++) {
        if (studentIds[i] == id) {
            return i;
        }
    }
    return -1;
}

void registerStudent() {
    if (totalStudents >= MAX_STUDENTS) {
        printf("Student limit reached.\n");
        return;
    }

    int Id;
    printf("Enter student ID (positive integer): ");
    scanf("%d", &Id);

    if (Id <= 0) {
        printf("Invalid ID. Must be a positive number.\n");
        return;
    }

    if (isIdTaken(Id)) {
        printf("Student ID already taken. Please try again.\n");
        return;
    }

    studentIds[totalStudents] = Id;

    // Clear input buffer before reading name
    while (getchar() != '\n');

    printf("Enter student name: ");
    scanf(" %[^\n]", studentNames[totalStudents]);

    printf("Enter amount paid by student: ");
    scanf("%d", &amountPaid[totalStudents]);

    feeStatus[totalStudents] = (amountPaid[totalStudents] >= REQUIRED_FEE) ? 1 : 0;

    // Initialize course registrations
    for (int i = 0; i < MAX_COURSES; i++) {
        courseRegistrations[totalStudents][i] = 0;
    }

    printf("Student registered. ID: %d\n", studentIds[totalStudents]);

    totalStudents++;
}

void registerForSemester() {
    int id, course;

    printf("Enter student ID: ");
    scanf("%d", &id);

    int index = getStudentIndexById(id);

    if (index == -1) {
        printf("Student ID not found.\n");
        return;
    }

    if (feeStatus[index] == 0) {
        printf("Fees not fully paid. Required: %d. Paid: %d. Cannot register.\n", REQUIRED_FEE, amountPaid[index]);
        return;
    }

    printf("Available Courses:\n");
    for (int i = 0; i < MAX_COURSES; i++) {
        printf("%d. %s\n", i + 1, courseList[i]);
    }

    printf("Enter course number to register: ");
    scanf("%d", &course);

    if (course < 1 || course > MAX_COURSES) {
        printf("Invalid course selection.\n");
        return;
    }

    courseRegistrations[index][course - 1] = 1;
    printf("Registered %s for student %s.\n", courseList[course - 1], studentNames[index]);
}

void registerForSupplementary() {
    int id, course;

    printf("Enter student ID: ");
    scanf("%d", &id);

    int index = getStudentIndexById(id);

    if (index == -1) {
        printf("Student ID not found.\n");
        return;
    }

    printf("Available Courses for Supplementary/Retake:\n");
    for (int i = 0; i < MAX_COURSES; i++) {
        printf("%d. %s\n", i + 1, courseList[i]);
    }

    printf("Enter course number: ");
    scanf("%d", &course);

    if (course < 1 || course > MAX_COURSES) {
        printf("Invalid course.\n");
        return;
    }

    // Just output a message here; registration can be tracked if needed
    printf("Student %s registered for %s (Supplementary/Retake).\n", studentNames[index], courseList[course - 1]);
}

void listRegisteredPerCourse() {
    int course;
    printf("Select course:\n");
    for (int i = 0; i < MAX_COURSES; i++) {
        printf("%d. %s\n", i + 1, courseList[i]);
    }

    printf("Enter course number: ");
    scanf("%d", &course);

    if (course < 1 || course > MAX_COURSES) {
        printf("Invalid course.\n");
        return;
    }

    printf("\nStudents registered for %s:\n", courseList[course - 1]);
    for (int i = 0; i < totalStudents; i++) {
        if (courseRegistrations[i][course - 1] == 1) {
            printf("ID: %d, Name: %s\n", studentIds[i], studentNames[i]);
        }
    }
}

void printAttendanceList() {
    int course;
    printf("Select course to print attendance list:\n");
    for (int i = 0; i < MAX_COURSES; i++) {
        printf("%d. %s\n", i + 1, courseList[i]);
    }

    printf("Enter course number: ");
    scanf("%d", &course);

    if (course < 1 || course > MAX_COURSES) {
        printf("Invalid course.\n");
        return;
    }

    printf("\nAttendance List for %s:\n", courseList[course - 1]);
    printf("-------------------------------\n");
    printf("ID\tName\n");

    for (int i = 0; i < totalStudents; i++) {
        if (courseRegistrations[i][course - 1] == 1) {
            printf("%d\t%s\n", studentIds[i], studentNames[i]);
        }
    }
}
