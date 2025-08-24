//STUDENT MANAGEMENT SYSTEM USING C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// Structure to store course information
struct Course {
    int courseId;
    char courseName[50];
    float assignmentMarks;
    float internalMarks;
    float externalMarks;
    float gpa;// New field to store GPA
};

// Structure to store student information
struct Student {
    int id;
    char name[50];
    unsigned long long int contact;
    char email[50];
    int numCourses;
    struct Course courses[10];// Assuming a maximum of 10 courses
};

// Function to display an error message and provide an option to enter the contact number again
unsigned long long int getValidContact() {
    unsigned long long int contact;
    char input[20];

    do {
        printf("Enter contact number (up to 10 digits): ");
        if (scanf("%llu", &contact) == 1) {
            sprintf(input, "%llu", contact);

            // Check if the entered string contains any non-numeric character
            bool hasNonNumeric = false;
            for (int i = 0; i < strlen(input); i++) {
                if (!isdigit(input[i])) {
                    hasNonNumeric = true;
                    break;
                }
            }

            // Check if the contact has only numbers
            if (!hasNonNumeric && strlen(input) <= 10) {
                break;
            } else {
                printf("Error: Invalid input. Contact number should only contain up to 10 numeric digits. Please try again.\n");
            }
        } else {
            // Clear the input buffer
            while (getchar() != '\n');
            printf("Error: Invalid input. Contact number should only contain numeric digits. Please try again.\n");
        }

    } while (1);

    return contact;
}

// Function to get a valid name (containing only characters)
void getValidName(char *name) {
    int i;
    do {
        printf("Enter name: ");
        scanf("%s", name);

// Check if the name contains only characters
        for (i = 0; i < strlen(name); i++) {
            if (!isalpha(name[i])) {
                printf("Error: Invalid input. Name should only contain characters. Please try again.\n");
                break;
            }
        }
    } while (i != strlen(name));  // Repeat until a valid name is entered
}

// Function to calculate GPA
float calculateGPA(float assignmentMarks, float internalMarks, float externalMarks) {
// Implement your GPA calculation logic here
    // For simplicity, a basic implementation is provided below.
    float totalMarks = assignmentMarks + internalMarks + externalMarks;
    if (totalMarks >= 300) {
        return 10.0;
    } else if (totalMarks >= 270) {
        return 9.0;
    } else if (totalMarks >= 240) {
        return 8.0;
    } else if (totalMarks >= 210) {
        return 7.0;
    } else if (totalMarks >= 180) {
        return 6.0;
    } else if (totalMarks >= 150) {
        return 5.0;
    } else if (totalMarks >= 120) {
        return 4.0;
    } else if (totalMarks >= 90) {
        return 3.0;
    } else if (totalMarks >= 60) {
        return 2.0;
    } else {
        return 1.0;
    }
}

// Function to calculate CGPA for all courses
float calculateCGPA(struct Student *student) {
    float totalCGPA = 0.0;
    for (int i = 0; i < student->numCourses; i++) {
        totalCGPA += student->courses[i].gpa;
    }
    return (totalCGPA / student->numCourses);
}

// Function to add a new student
void addStudent(struct Student *students, int *count) {
    int newStudentID;
    
    // Check for duplicate IDs
    do {
        printf("Enter student ID: ");
        scanf("%d", &newStudentID);

        int duplicateID = 0;
        for (int i = 0; i < *count; i++) {
            if (students[i].id == newStudentID) {
                duplicateID = 1;
                printf("Error: Student with the same ID already exists. Please enter a unique ID.\n");
                break;
            }
        }

        if (!duplicateID) {
            break;// Unique ID, exit the loop
        }

    } while (1);

    students[*count].id = newStudentID;
   
 // Get a valid name
    getValidName(students[*count].name);
  
  // Validate and get contact
    students[*count].contact = getValidContact();
    unsigned long long int validContact = getValidContact();
    printf("Valid contact number: %llu\n", validContact);

    // Validate and get email
    while (1) {
        printf("Enter email (with @gmail.com extension): ");
        scanf("%s", students[*count].email);
        if (strstr(students[*count].email, "@gmail.com") != NULL) {
            break;
        }
        printf("Error: Email must have @gmail.com extension. Please try again.\n");
    }
   
 // Get number of courses
    printf("Enter the number of courses: ");
    scanf("%d", &students[*count].numCourses);

    // Get details for each course
        for (int i = 0; i < students[*count].numCourses; i++) {
        printf("Enter details for Course %d:\n", i + 1);
        printf("Enter course ID: ");
        scanf("%d", &students[*count].courses[i].courseId);

        printf("Enter course name: ");
        scanf("%s", students[*count].courses[i].courseName);
        // Enter marks for the course
        printf("Enter assignment marks for Course %d (-1 if not applicable): ", i + 1);
        scanf("%f", &students[*count].courses[i].assignmentMarks);

        if (students[*count].courses[i].assignmentMarks == -1) {
           // Set other marks to -1 if assignment marks are not applicable
            students[*count].courses[i].internalMarks = -1;
            students[*count].courses[i].externalMarks = -1;
        } else {
            // Enter internal marks for the course
            printf("Enter internal marks for Course %d (-1 if not applicable): ", i + 1);
            scanf("%f", &students[*count].courses[i].internalMarks);

            // Enter external marks for the course
            printf("Enter external marks for Course %d (-1 if not applicable): ", i + 1);
            scanf("%f", &students[*count].courses[i].externalMarks);
        }

        // Calculate GPA and store it
        students[*count].courses[i].gpa = calculateGPA(
            students[*count].courses[i].assignmentMarks,
            students[*count].courses[i].internalMarks,
            students[*count].courses[i].externalMarks
        );
    }

    (*count)++;
}
// Function to display a particular student
void displayStudent(struct Student *students, int count, int studentID) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == studentID) {
            printf("\n\nStudent Profile:\n");
            printf("ID: %d\n", students[i].id);
            printf("Name: %s\n", students[i].name);
            printf("Contact: %llu\n", students[i].contact);
            printf("Email: %s\n", students[i].email);
            // Display details for each course with GPA
            printf("Courses:\n");
            for (int j = 0; j < students[i].numCourses; j++) {
                printf("Course %d - ID: %d, Name: %s, Assignment Marks: %.2f, Internal Marks: %.2f, External Marks: %.2f, GPA: %.2f\n",
                       j + 1, students[i].courses[j].courseId, students[i].courses[j].courseName,
                       students[i].courses[j].assignmentMarks, students[i].courses[j].internalMarks,
                       students[i].courses[j].externalMarks, students[i].courses[j].gpa);
            }
            // Display overall CGPA
            printf("Overall CGPA: %.2f\n", calculateCGPA(students + i));
            return;
        }
    }
    printf("Student with ID %d not found.\n", studentID);
}


// Function to display all students
void displayAllStudents(struct Student *students, int count) {
    printf("\n\nStudent List:\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d, Name: %s, Contact: %llu, Email: %s\n", students[i].id, students[i].name,
               students[i].contact, students[i].email);

        // Display details for each course with GPA
        printf("Courses:\n");
        for (int j = 0; j < students[i].numCourses; j++) {
            printf("Course %d - ID: %d, Name: %s, Assignment Marks: %.2f, Internal Marks: %.2f, External Marks: %.2f, GPA: %.2f\n",
                   j + 1, students[i].courses[j].courseId, students[i].courses[j].courseName,
                   students[i].courses[j].assignmentMarks, students[i].courses[j].internalMarks,
                   students[i].courses[j].externalMarks, students[i].courses[j].gpa);
        }
        // Display overall CGPA
        printf("Overall CGPA: %.2f\n", calculateCGPA(students + i));
    }
}

// Function to edit a student's information
void editStudent(struct Student *students, int count, int studentID) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == studentID) {
            char editChoice;
            printf("Do you want to edit the name? (y/n): ");
            scanf(" %c", &editChoice);
            if (editChoice == 'y' || editChoice == 'Y') {
                getValidName(students[i].name);
            }

            printf("Do you want to edit the contact? (y/n): ");
            scanf(" %c", &editChoice);
            if (editChoice == 'y' || editChoice == 'Y') {
                students[i].contact = getValidContact();
            }

            printf("Do you want to edit the email? (y/n): ");
            scanf(" %c", &editChoice);
            if (editChoice == 'y' || editChoice == 'Y') {
                while (1) {
                    printf("Enter new email (with @gmail.com extension): ");
                    scanf("%s", students[i].email);
                    if (strstr(students[i].email, "@gmail.com") != NULL) {
                        break;
                    }
                    printf("Error: Email must have @gmail.com extension. Please try again.\n");
                }
            }

            // Edit details for each course
            for (int j = 0; j < students[i].numCourses; j++) {
                printf("Do you want to edit details for Course %d? (y/n): ", j + 1);
                scanf(" %c", &editChoice);
                if (editChoice == 'y' || editChoice == 'Y') {
                    printf("Enter new course ID: ");
                    scanf("%d", &students[i].courses[j].courseId);

                    printf("Enter new course name: ");
                    scanf("%s", students[i].courses[j].courseName);

                    // Enter new marks for the course
                    printf("Enter new assignment marks for Course %d (-1 if not applicable): ", j + 1);
                    scanf("%f", &students[i].courses[j].assignmentMarks);

                    if (students[i].courses[j].assignmentMarks == -1) {
                        students[i].courses[j].internalMarks = -1;
                        students[i].courses[j].externalMarks = -1;
                    } else {
                        // Enter new internal marks for the course
                        printf("Enter new internal marks for Course %d (-1 if not applicable): ", j + 1);
                        scanf("%f", &students[i].courses[j].internalMarks);
                         // Enter new external marks for the course
                        printf("Enter new external marks for Course %d (-1 if not applicable): ", j + 1);
                        scanf("%f", &students[i].courses[j].externalMarks);
                    }
                }
            }

            printf("Student information updated successfully.\n");
            return;
        }
    }
    printf("Student with ID %d not found.\n", studentID);
}
// Function to delete a student
void deleteStudent(struct Student *students, int *count, int studentID) {
    for (int i = 0; i < *count; i++) {
        if (students[i].id == studentID) {
            for (int j = i; j < *count - 1; j++) {
                students[j] = students[j + 1];
            }
            (*count)--;
            printf("Student with ID %d deleted successfully.\n", studentID);
            return;
        }
    }
    printf("Student with ID %d not found.\n", studentID);
}

// Function to delete all students
void deleteAllStudents(int *count) {
    *count = 0;
    printf("All students deleted successfully.\n");
}

// Function to save student information to a file
void saveStudentInfo(struct Student *students, int count) {
    FILE *file = fopen("student_info.txt", "w");
    if (file == NULL) {
        printf("Error: Unable to save student information.\n");
        return;
    }

    fprintf(file, "%d\n", count);

    for (int i = 0; i < count; i++) {
        fprintf(file, "%d %s %llu %s %d\n", students[i].id, students[i].name, students[i].contact,
                students[i].email, students[i].numCourses);

        for (int j = 0; j < students[i].numCourses; j++) {
            fprintf(file, "%d %s %.2f %.2f %.2f\n", students[i].courses[j].courseId,
                    students[i].courses[j].courseName, students[i].courses[j].assignmentMarks,
                    students[i].courses[j].internalMarks, students[i].courses[j].externalMarks);
        }
    }

    fclose(file);
}

// Function to load student information from a file
void loadStudentInfo(struct Student *students, int *count) {
    FILE *file = fopen("student_info.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to load student information.\n");
        return;
    }

    fscanf(file, "%d", count);

    for (int i = 0; i < *count; i++) {
        fscanf(file, "%d %s %llu %s %d", &students[i].id, students[i].name, &students[i].contact,
                students[i].email, &students[i].numCourses);

        for (int j = 0; j < students[i].numCourses; j++) {
            fscanf(file, "%d %s %f %f %f", &students[i].courses[j].courseId,
                    students[i].courses[j].courseName, &students[i].courses[j].assignmentMarks,
                    &students[i].courses[j].internalMarks, &students[i].courses[j].externalMarks);

            students[i].courses[j].gpa = calculateGPA(
                students[i].courses[j].assignmentMarks,
                students[i].courses[j].internalMarks,
                students[i].courses[j].externalMarks
            );
        }
    }

    fclose(file);
}
// Function to display user guidelines
void displayUserGuidelines() {
    printf("\nUser Guidelines:\n");
    printf("1. To add a new student, choose option [1] and enter the required details.\n");
    printf("2. To view all students, choose option [2].\n");
    printf("3. To search and view a particular student profile, choose option [3] and enter the student ID.\n");
    printf("4. To edit a student, choose option [4] and follow the prompts.\n");
    printf("5. To delete a student, choose option [5] and enter the student ID.\n");
    printf("6. To delete all students, choose option [6].\n");
    printf("7. To save student information, choose option [7].\n");
    printf("8. To load student information, choose option [8].\n");
    printf("9. To clear the window, choose option [9].\n");
    printf("10. For user guidelines, choose option [10].\n");
    printf("11. For information about the program, choose option [11].\n");
    printf("0. To exit the program, choose option [0].\n");
}

// Function to display information about the program
void displayAboutUs() {
    printf("\nAbout Us:\n");
    printf("This program is a Student Management System developed in C language.\n");
    printf("It allows users to manage student information, perform various operations, and store data.\n");
    printf("Version: 1.0\n");
    printf("This project is devoloped by \n");
    printf("POTTURU VENKAT (22BBTCA118)\n");
    printf("KASA ANANYA (22BBTCA075)\n");
    printf("KALAVA CHANDRAKANTH REDDY (22BBTCA072)\n");
    printf("KALAKATA THRIVENDAR REDDY (22BBTCA071)\n");
}

int main() {
    struct Student students[100]; // Assuming a maximum of 100 students
    int count = 0;
    int choice;
    int userType; // 1 for admin, 2 for student
    int userID;   // Admin or student ID for login
    int attempts; // Maximum login attempts

    // Hardcoded admin credentials
    int adminID = 123;
    int adminPassword = 456;

    // Load previous student information
    loadStudentInfo(students, &count);

    do {
        attempts = 3; // Maximum login attempts
        printf("\n\nStudent Management System\n");
        printf("1. Login\n");
        printf("0. Exit the Program\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            do {
                printf("Enter user type (1 for Admin, 2 for Student): ");
                scanf("%d", &userType);

                if (userType == 1) {
                    printf("Enter admin ID: ");
                    scanf("%d", &userID);
                    printf("Enter admin password: ");
                    int password;
                    scanf("%d", &password);

                    if (userID == adminID && password == adminPassword) {
                        attempts = 0; // Successful login, exit loop
                        break;
                    } else {
                        printf("Invalid admin credentials. Please try again.\n");
                    }
                } else if (userType == 2) {
                    printf("Enter student ID: ");
                    scanf("%d", &userID);

                    // Check if the student ID exists
                    int studentExists = 0;
                    for (int i = 0; i < count; i++) {
                        if (students[i].id == userID) {
                            studentExists = 1;
                            break;
                        }
                    }

                    if (studentExists) {
                        attempts = 0; // For simplicity, consider student login as successful
                        break;
                    } else {
                        printf("Student with ID %d not found. Please try again.\n", userID);
                    }
                } else {
                    printf("Invalid user type. Please try again.\n");
                }

                attempts--;
                if (attempts > 0) {
                    printf("You have %d attempts remaining.\n", attempts);
                } else {
                    printf("Maximum login attempts reached. Exiting...\n");
                    exit(0);
                }

            } while (attempts > 0);

            // Continue with the rest of the program based on successful login
            do {
                printf("\n\nStudent Management System\n");
                if (userType == 1) { // Admin Menu
                    printf("1. Add A New Student\n");
                    printf("2. Show All Students\n");
                    printf("3. Search A Student\n");
                    printf("4. Edit A Student\n");
                    printf("5. Delete A Student\n");
                    printf("6. Delete All Students\n");
                    printf("7. Save Student Information\n");
                    printf("8. Load Student Information\n");
                    printf("9. User Guideline\n");
                    printf("10. About Us\n");
                    printf("0. Logout\n");
                } else if (userType == 2) { // Student Menu
                    printf("1. View Profile\n");
                    printf("0. Logout\n");
                }

                printf("Enter your choice: ");
                scanf("%d", &choice);

                switch (choice) {
                    case 1:
                         if (userType == 1) {
                            addStudent(students, &count);
                        } else if (userType == 2) {
                            // Implement student view profile logic
                            displayStudent(students, count, userID);
                        }
                        break;
                    case 2:
                         if (userType == 1) {
                            displayAllStudents(students, count);
                         }else if (userType == 2) {
                        printf("no such option select from listed options only.\n");
                        }
                        break;
                    case 3:
                       if(userType == 1){
                        printf("Enter student ID to search: ");
                        int searchID;
                        scanf("%d", &searchID);
                        displayStudent(students, count, searchID);
                       }else if (userType == 2) {
                        printf("no such option select from listed options only.\n");
                        }
                        break;
                    case 4:
			if(userType == 1){
                        printf("Enter student ID to edit: ");
                        int editID;
                        scanf("%d", &editID);
                        editStudent(students, count, editID);
			 }else if (userType == 2) {
                        printf("no such option select from listed options only.\n");
                        }
                        break;
                    case 5:
			if(userType == 1){
                        printf("Enter student ID to delete: ");
                        int deleteID;
                        scanf("%d", &deleteID);
                        deleteStudent(students, &count, deleteID);
			 }else if (userType == 2) {
                        printf("no such option select from listed options only.\n");
                        }
                        break;
                    case 6:
			if(userType == 1){
                        deleteAllStudents(&count);
			 }else if (userType == 2) {
                        printf("no such option select from listed options only.\n");
                        }
                        break;
                    case 7:
			if(userType == 1){
                        saveStudentInfo(students, count);
                        printf("Student information saved successfully.\n");
			 }else if (userType == 2) {
                        printf("no such option select from listed options only.\n");
                        }
                        break;
                    case 8:
			if(userType == 1){
                        loadStudentInfo(students, &count);
                        printf("Student information loaded successfully.\n");
			 }else if (userType == 2) {
                        printf("no such option select from listed options only.\n");
                        }
                        break;
                    case 9:
			if(userType == 1){
                        displayUserGuidelines();
			 }else if (userType == 2) {
                        printf("no such option select from listed options only.\n");
                        }
                        break;
                    case 10:
			if(userType == 1){
                        displayAboutUs();
			 }else if (userType == 2) {
                        printf("no such option select from listed options only.\n");
                        }
                        break;
                    case 0:
                        printf("Logging out...\n");
                        break;
                    default:
                        printf("Invalid choice. Please try again.\n");
                }

            } while (choice != 0);

        } else if (choice == 0) {
            printf("Exiting the program...\n");
        } else {
            printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}