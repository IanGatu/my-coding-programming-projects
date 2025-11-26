#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    char id[30];
    char name[50];
} Student;

typedef struct {
    char id[30];
    char name[50];
    char venue[50];
    char time[10];
} Class;

typedef struct {
    char date[15];
    char class_id[30];
    char student_id[30];
    char status;
} Attendance;

Student students[MAX];
Class classes[MAX];
Attendance records[MAX * MAX];

int student_count = 0, class_count = 0, attendance_count = 0;

// Load functions
void loadStudents() {
    FILE *f = fopen("students.txt", "r");
    if (f == NULL) return;
    while (fscanf(f, " %[^\t]\t%[^\n]", students[student_count].id, students[student_count].name) == 2) {
        student_count++;
    }
    fclose(f);
}

void loadClasses() {
    FILE *f = fopen("classes.txt", "r");
    if (f == NULL) return;
    while (fscanf(f, " %[^\t]\t%[^\t]\t%[^\t]\t%[^\n]", classes[class_count].id, classes[class_count].name, classes[class_count].venue, classes[class_count].time) == 4) {
        class_count++;
    }
    fclose(f);
}

void loadAttendance() {
    FILE *f = fopen("attendance.txt", "r");
    if (f == NULL) return;
    while (fscanf(f, " %[^\t]\t%[^\t]\t%[^\t]\t%c", records[attendance_count].date, records[attendance_count].class_id, records[attendance_count].student_id, &records[attendance_count].status) == 4) {
        attendance_count++;
    }
    fclose(f);
}

// Save functions
void saveStudents() {
    FILE *f = fopen("students.txt", "w");
    for (int i = 0; i < student_count; i++) {
        fprintf(f, "%s\t%s\n", students[i].id, students[i].name);
    }
    fclose(f);
}

void saveClasses() {
    FILE *f = fopen("classes.txt", "w");
    for (int i = 0; i < class_count; i++) {
        fprintf(f, "%s\t%s\t%s\t%s\n", classes[i].id, classes[i].name, classes[i].venue, classes[i].time);
    }
    fclose(f);
}

void saveAttendance() {
    FILE *f = fopen("attendance.txt", "w");
    for (int i = 0; i < attendance_count; i++) {
        fprintf(f, "%s\t%s\t%s\t%c\n", records[i].date, records[i].class_id, records[i].student_id, records[i].status);
    }
    fclose(f);
}

void addStudent() {
    printf("Enter Student ID: ");
    scanf(" %[^\n]", students[student_count].id);
    printf("Enter Student Name: ");
    scanf(" %[^\n]", students[student_count].name);
    student_count++;
    printf("Student added successfully!\n");
}

void addClass() {
    printf("Enter Class ID: ");
    scanf(" %[^\n]", classes[class_count].id);
    printf("Enter Course Name: ");
    scanf(" %[^\n]", classes[class_count].name);
    printf("Enter Venue: ");
    scanf(" %[^\n]", classes[class_count].venue);
    printf("Enter Time (HH:MM): ");
    scanf(" %[^\n]", classes[class_count].time);
    class_count++;
    printf("Class scheduled successfully!\n");
}

void markAttendance() {
    char date[15], class_id[30];
    printf("Enter Date (DD/MM/YYYY): ");
    scanf(" %[^\n]", date);
    printf("Enter Class ID: ");
    scanf(" %[^\n]", class_id);

    int found = 0;
    for (int i = 0; i < class_count; i++) {
        if (strcmp(class_id, classes[i].id) == 0) {
            found = 1;
            for (int j = 0; j < student_count; j++) {
                printf("Student: %s (%s)\nPresent? (y/n): ", students[j].name, students[j].id);
                char choice;
                scanf(" %c", &choice);

                records[attendance_count++] = (Attendance){
                    .status = (choice == 'y' || choice == 'Y') ? 'P' : 'A'
                };
                strcpy(records[attendance_count - 1].date, date);
                strcpy(records[attendance_count - 1].class_id, class_id);
                strcpy(records[attendance_count - 1].student_id, students[j].id);
            }
            break;
        }
    }

    if (!found)
        printf("Class not found!\n");
}

void studentReport() {
    char sid[30];
    printf("Enter Student ID: ");
    scanf(" %[^\n]", sid);

    printf("Attendance Report for %s\n", sid);
    printf("Date        Course       Status\n");
    for (int i = 0; i < attendance_count; i++) {
        if (strcmp(records[i].student_id, sid) == 0) {
            for (int j = 0; j < class_count; j++) {
                if (strcmp(records[i].class_id, classes[j].id) == 0) {
                    printf("%-12s %-12s %c\n", records[i].date, classes[j].name, records[i].status);
                    break;
                }
            }
        }
    }
}

void courseReport() {
    char cid[30];
    printf("Enter Course ID: ");
    scanf(" %[^\n]", cid);

    printf("Class Report for %s\n", cid);
    printf("Date        Student       Status\n");
    for (int i = 0; i < attendance_count; i++) {
        if (strcmp(records[i].class_id, cid) == 0) {
            for (int j = 0; j < student_count; j++) {
                if (strcmp(records[i].student_id, students[j].id) == 0) {
                    printf("%-12s %-12s %c\n", records[i].date, students[j].name, records[i].status);
                    break;
                }
            }
        }
    }
}

int main() {
    loadStudents();
    loadClasses();
    loadAttendance();

    int choice;
    while (1) {
        printf("\n=== Attendance Management System ===\n");
        printf("1. Add New Student\n");
        printf("2. Schedule Class\n");
        printf("3. Mark Attendance\n");
        printf("4. Student Attendance Report\n");
        printf("5. Course Attendance Report\n");
        printf("6. Save and Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: addClass(); break;
            case 3: markAttendance(); break;
            case 4: studentReport(); break;
            case 5: courseReport(); break;
            case 6:
                saveStudents();
                saveClasses();
                saveAttendance();
                printf("Data saved. Goodbye!\n");
                return 0;
            default: printf("Invalid choice!\n");
}
}
}
