#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* ================= STRUCTURES ================= */
struct Student {
    int id;
    char name[50];
    int className;
    int marks[3]; 
    int attendance; 
};

struct Teacher {
    int id;
    char name[50];
    int classAssigned;
    int attendance;
};

struct Subject {
    int id;
    char name[30];
    int classLevel;
};

/* ================= GLOBAL VARIABLES ================= */
struct Student students[50];
struct Teacher teachers[20];
struct Subject subjects[3]; // ৩টি সাবজেক্টের জন্য

int studentCount = 0, teacherCount = 0, subjectCount = 0;
int currentUserRole = 0; // 1: Admin, 2: Teacher

/* ================= 7. USER LOGIN SYSTEM [cite: 75-79] ================= */
int login() {
    char user[20], pass[20];
    printf("\n--- Login System ---\n");
    printf("Username: "); 
    scanf("%s", user);
    printf("Password: "); 
    scanf("%s", pass);

    if (strcmp(user, "group1") == 0 && strcmp(pass, "group1mzss") == 0) {
        currentUserRole = 1; 
        return 1;
    } else if (strcmp(user, "teacher") == 0 && strcmp(pass, "t123") == 0) {
        currentUserRole = 2; 
        return 1;
    }
    return 0;
}

/* ================= 1. STUDENT MANAGEMENT [cite: 36-44] ================= */
void manageStudents() {
    int ch, id;
    printf("\nStudent Management:\n1.Add 2.Edit 3.Delete 4.Search 5.Display\nChoice: "); 
    scanf("%d", &ch);
    
    if(ch == 1) {
        printf("ID: "); scanf("%d", &students[studentCount].id);
        printf("Name: "); scanf(" %[^\n]", students[studentCount].name);
        printf("Class: "); scanf("%d", &students[studentCount].className);
        students[studentCount].attendance = 0;
        studentCount++;
        printf("Student Added!\n");
    } else if(ch == 3) {
        printf("ID to Delete: "); scanf("%d", &id);
        for(int i=0; i<studentCount; i++) {
            if(students[i].id == id) {
                for(int j=i; j<studentCount-1; j++) students[j] = students[j+1];
                studentCount--; 
                printf("Deleted!\n");
                return;
            }
        }
    } else if(ch == 5) {
        printf("\nID\tName\t\tClass\n");
        for(int i=0; i<studentCount; i++) 
            printf("%d\t%-15s\t%d\n", students[i].id, students[i].name, students[i].className);
    }
}

/* ================= 2. TEACHER MANAGEMENT [cite: 45-54] ================= */
void manageTeachers() {
    if(currentUserRole != 1) { printf("Admin only!\n"); return; }
    int ch, id;
    printf("\nTeacher Management:\n1.Add 2.Update 3.Remove 4.Display\nChoice: "); 
    scanf("%d", &ch);
    
    if(ch == 1) {
        printf("ID: "); scanf("%d", &teachers[teacherCount].id);
        printf("Name: "); scanf(" %[^\n]", teachers[teacherCount].name);
        printf("Class: "); scanf("%d", &teachers[teacherCount].classAssigned);
        teacherCount++;
    } else if(ch == 4) {
        printf("\nID\tTeacher Name\t\tClass\n");
        for(int i=0; i<teacherCount; i++) 
            printf("%d\t%-15s\t%d\n", teachers[i].id, teachers[i].name, teachers[i].classAssigned);
    }
}

/* ================= 4. ATTENDANCE MANAGEMENT [cite: 60-65] ================= */
void markAttendance() {
    int type, id, found = 0;
    printf("1.Student 2.Teacher: "); 
    scanf("%d", &type);
    printf("Enter ID: "); 
    scanf("%d", &id);

    if(type == 1) { // স্টুডেন্ট অ্যাটেনডেন্স [cite: 63]
        for(int i = 0; i < studentCount; i++) {
            if(students[i].id == id) {
                students[i].attendance = 1;
                printf("Attendance Done! Student Name: %s, ID: %d is now Present.\n", students[i].name, students[i].id);
                found = 1;
                break;
            }
        }
    } else { // টিচার অ্যাটেনডেন্স [cite: 64]
        for(int i = 0; i < teacherCount; i++) {
            if(teachers[i].id == id) {
                teachers[i].attendance = 1;
                printf("Attendance Done! Teacher Name: %s, ID: %d is now Present.\n", teachers[i].name, teachers[i].id);
                found = 1;
                break;
            }
        }
    }

    if(!found) {
        printf("Error: ID %d not found in the system!\n", id);
    }
}
/* ================= 5. RESULT & 6. SUBJECT MGT [cite: 66-74] ================= */
void manageResults() {
    int id;
    printf("Student ID: "); scanf("%d", &id);
    for(int i=0; i<studentCount; i++) if(students[i].id == id) {
        printf("Enter Marks for the following subjects:\n");
        for(int j=0; j<subjectCount; j++) {
            printf("%s: ", subjects[j].name);
            scanf("%d", &students[i].marks[j]);
        }
        printf("Marks Added!\n");
        return;
    }
}

void showMarksheet() {
    int id; 
    printf("Enter ID: "); scanf("%d", &id);
    for(int i=0; i<studentCount; i++) if(students[i].id == id) {
        int t = 0;
        printf("\n--- Marksheet: %s ---\n", students[i].name);
        printf("Class: %d\n", students[i].className);
        printf("------------------------------\n");
        for(int j=0; j<subjectCount; j++) { 
            printf("%-12s: %d\n", subjects[j].name, students[i].marks[j]); 
            t += students[i].marks[j]; 
        }
        float avg = (float)t/subjectCount;
        printf("------------------------------\n");
        printf("Avg: %.2f | Grade: %s\n", avg, (avg>=80)?"A+":(avg>=60)?"A":(avg>=40)?"B":"F");
        return;
    }
    printf("Student not found!\n");
}

/* ================= 8. REPORT GENERATION [cite: 80-86] ================= */
void generateReports() {
    printf("\n--- Attendance Report ---\n");
    printf("Present Students: ");
    for(int i=0; i<studentCount; i++) if(students[i].attendance) printf("%s ", students[i].name);
    printf("\nPresent Teachers: ");
    for(int i=0; i<teacherCount; i++) if(teachers[i].attendance) printf("%s ", teachers[i].name);
    printf("\n");
}

/* ================= MAIN FUNCTION ================= */
int main() {
    // সাবজেক্টের নাম সেট করা 
    strcpy(subjects[0].name, "Mathematics");
    strcpy(subjects[1].name, "English");
    strcpy(subjects[2].name, "Physics");
    subjectCount = 3;

    // Initial Student Data [cite: 16]
    students[0] = (struct Student){101, "Menhajul Islam", 10, {85, 80, 90}, 0};
    students[1] = (struct Student){102, "Zobaida Akter", 10, {70, 75, 65}, 0};
    studentCount = 2;

    teachers[0] = (struct Teacher){201, "Jannat Nisha", 10, 0};
    teacherCount = 1;

    if(!login()) {
        printf("Login Failed!\n");
        return 0;
    }

    int choice;
    while(1) {
        printf("\n===== MENU (%s) =====\n", (currentUserRole==1)?"Admin":"Teacher");
        printf("1.Students 2.Teachers 3.Attendance 4.Add Marks 5.Marksheet 6.Reports 0.Exit\n");
        printf("Choice: ");
        if(scanf("%d", &choice) != 1) break;

        switch(choice) {
            case 1: manageStudents(); break;
            case 2: manageTeachers(); break;
            case 3: markAttendance(); break;
            case 4: manageResults(); break;
            case 5: showMarksheet(); break;
            case 6: generateReports(); break;
            case 0: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
