
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for student records
struct Student {
    int roll_number;
    char name[50];
    char address[100];
    float marks;
};

// Function prototypes
void add_record();
void display_records();
void search_record();
void update_record();
void delete_record();
void print_menu();

int main() {
    int choice;
    print_menu();

    while (1) {
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_record();
                break;
            case 2:
                display_records();
                break;
            case 3:
                search_record();
                break;
            case 4:
                update_record();
                break;
            case 5:
                delete_record();
                break;
            case 6:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
        print_menu();
    }

    return 0;
}

// Function to print the menu options
void print_menu() {
    printf("\n--- Student Management System ---\n");
    printf("1. Add a new student record\n");
    printf("2. Display all student records\n");
    printf("3. Search for a student record\n");
    printf("4. Update a student record\n");
    printf("5. Delete a student record\n");
    printf("6. Exit\n");
}

// Function to add a new student record
void add_record() {
    struct Student student;
    FILE *file_ptr;

    file_ptr = fopen("students.dat", "ab"); // Open file in append binary mode
    if (file_ptr == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("\nEnter student roll number: ");
    scanf("%d", &student.roll_number);
    printf("Enter student name: ");
    getchar(); // Clear the input buffer
    fgets(student.name, sizeof(student.name), stdin);
    student.name[strcspn(student.name, "\n")] = 0; // Remove trailing newline
    printf("Enter student address: ");
    fgets(student.address, sizeof(student.address), stdin);
    student.address[strcspn(student.address, "\n")] = 0; // Remove trailing newline
    printf("Enter student marks: ");
    scanf("%f", &student.marks);

    fwrite(&student, sizeof(struct Student), 1, file_ptr);
    fclose(file_ptr);
    printf("Student record added successfully!\n");
}

// Function to display all student records
void display_records() {
    struct Student student;
    FILE *file_ptr;

    file_ptr = fopen("students.dat", "rb"); // Open file in read binary mode
    if (file_ptr == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("\n--- All Student Records ---\n");
    printf("Roll No.\tName\t\tAddress\t\t\tMarks\n");
    printf("----------------------------------------------------\n");
    while (fread(&student, sizeof(struct Student), 1, file_ptr) == 1) {
        printf("%d\t\t%s\t\t%s\t\t%.2f\n", student.roll_number, student.name, student.address, student.marks);
    }

    fclose(file_ptr);
}

// Function to search for a student record by roll number
void search_record() {
    int roll_number, found = 0;
    struct Student student;
    FILE *file_ptr;

    printf("\nEnter the roll number to search: ");
    scanf("%d", &roll_number);

    file_ptr = fopen("students.dat", "rb");
    if (file_ptr == NULL) {
        printf("No records found.\n");
        return;
    }

    while (fread(&student, sizeof(struct Student), 1, file_ptr) == 1) {
        if (student.roll_number == roll_number) {
            printf("\nRecord found:\n");
            printf("Roll No.: %d\n", student.roll_number);
            printf("Name: %s\n", student.name);
            printf("Address: %s\n", student.address);
            printf("Marks: %.2f\n", student.marks);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nRecord with roll number %d not found.\n", roll_number);
    }

    fclose(file_ptr);
}

// Function to update a student record
void update_record() {
    int roll_number, found = 0;
    struct Student student;
    FILE *file_ptr, *temp_ptr;

    printf("\nEnter the roll number of the student to update: ");
    scanf("%d", &roll_number);

    file_ptr = fopen("students.dat", "rb+"); // Open for read and write binary
    if (file_ptr == NULL) {
        printf("No records found.\n");
        return;
    }

    while (fread(&student, sizeof(struct Student), 1, file_ptr) == 1) {
        if (student.roll_number == roll_number) {
            printf("\nRecord found. Enter new details:\n");
            printf("Enter new student name: ");
            getchar(); // Clear the input buffer
            fgets(student.name, sizeof(student.name), stdin);
            student.name[strcspn(student.name, "\n")] = 0;
            printf("Enter new student address: ");
            fgets(student.address, sizeof(student.address), stdin);
            student.address[strcspn(student.address, "\n")] = 0;
            printf("Enter new student marks: ");
            scanf("%f", &student.marks);

            fseek(file_ptr, -sizeof(struct Student), SEEK_CUR); // Move back one record
            fwrite(&student, sizeof(struct Student), 1, file_ptr); // Overwrite the record
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nRecord with roll number %d not found.\n", roll_number);
    } else {
        printf("\nRecord updated successfully.\n");
    }

    fclose(file_ptr);
}

// Function to delete a student record
void delete_record() {
    int roll_number, found = 0;
    struct Student student;
    FILE *file_ptr, *temp_ptr;

    printf("\nEnter the roll number of the student to delete: ");
    scanf("%d", &roll_number);

    file_ptr = fopen("students.dat", "rb");
    if (file_ptr == NULL) {
        printf("No records found.\n");
        return;
    }
    temp_ptr = fopen("temp.dat", "wb");
    if (temp_ptr == NULL) {
        printf("Error creating temporary file.\n");
        fclose(file_ptr);
        return;
    }

    while (fread(&student, sizeof(struct Student), 1, file_ptr) == 1) {
        if (student.roll_number != roll_number) {
            fwrite(&student, sizeof(struct Student), 1, temp_ptr);
        } else {
            found = 1;
        }
    }

    fclose(file_ptr);
    fclose(temp_ptr);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found) {
        printf("\nRecord with roll number %d deleted successfully.\n", roll_number);
    } else {
        printf("\nRecord with roll number %d not found.\n", roll_number);
    }
}
