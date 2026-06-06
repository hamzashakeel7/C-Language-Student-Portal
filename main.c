#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100

// Defining the structure as per the proposal concepts
struct Student {
    int id;
    char name[50];
    float marks;
};

// Global array to hold student records and a counter
struct Student students[MAX_STUDENTS];
int studentCount = 0;

// Function Prototypes
void addStudent();
void displayAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main() {
    int choice;

    // Menu-driven system using loops and switch cases
    while(1) {
        printf("\n=== Student Management System ===\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student Record\n");
        printf("5. Delete Student Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: 
                printf("Exiting the program...\n");
                return 0;
            default: 
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

// 1. Add Student Record
void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("System is full! Cannot add more students.\n");
        return;
    }
    
    printf("\n--- Add Student ---\n");
    printf("Enter Student ID: ");
    scanf("%d", &students[studentCount].id);
    
    // Clearing the input buffer before taking string input
    while ((getchar()) != '\n'); 
    
    printf("Enter Student Name: ");
    fgets(students[studentCount].name, sizeof(students[studentCount].name), stdin);
    students[studentCount].name[strcspn(students[studentCount].name, "\n")] = 0; // Remove trailing newline
    
    printf("Enter Marks: ");
    scanf("%f", &students[studentCount].marks);
    
    studentCount++;
    printf("Student added successfully!\n");
}

// 2. Display All Students
void displayAllStudents() {
    if (studentCount == 0) {
        printf("\nNo student records found.\n");
        return;
    }
    
    printf("\n--- All Students ---\n");
    printf("%-10s %-30s %-10s\n", "ID", "Name", "Marks");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%-10d %-30s %-10.2f\n", students[i].id, students[i].name, students[i].marks);
    }
}

// 3. Search Student by ID
void searchStudent() {
    int searchId;
    int found = 0;
    
    printf("\n--- Search Student ---\n");
    printf("Enter Student ID to search: ");
    scanf("%d", &searchId);
    
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == searchId) {
            printf("\nStudent Found!\n");
            printf("ID: %d\n", students[i].id);
            printf("Name: %s\n", students[i].name);
            printf("Marks: %.2f\n", students[i].marks);
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("Student with ID %d not found.\n", searchId);
    }
}

// 4. Update Student Record
void updateStudent() {
    int updateId;
    int found = 0;
    
    printf("\n--- Update Student ---\n");
    printf("Enter Student ID to update: ");
    scanf("%d", &updateId);
    
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == updateId) {
            printf("Current Name: %s\n", students[i].name);
            printf("Current Marks: %.2f\n", students[i].marks);
            
            while ((getchar()) != '\n'); // Clear buffer
            
            printf("Enter New Name: ");
            fgets(students[i].name, sizeof(students[i].name), stdin);
            students[i].name[strcspn(students[i].name, "\n")] = 0;
            
            printf("Enter New Marks: ");
            scanf("%f", &students[i].marks);
            
            printf("Student record updated successfully!\n");
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("Student with ID %d not found.\n", updateId);
    }
}

// 5. Delete Student Record
void deleteStudent() {
    int deleteId;
    int found = 0;
    
    printf("\n--- Delete Student ---\n");
    printf("Enter Student ID to delete: ");
    scanf("%d", &deleteId);
    
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == deleteId) {
            // Shift elements to the left to overwrite the deleted record
            for (int j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            studentCount--;
            printf("Student record deleted successfully!\n");
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("Student with ID %d not found.\n", deleteId);
    }
}