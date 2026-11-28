#include <stdio.h>
#include <string.h>

#define FILE_NAME "employees.txt"
#define TEMP_FILE "temp.txt"

struct Employee {
    int id;
    char name[50];
    float salary;
};

void addEmployee() {
    struct Employee e;
    FILE *f = fopen(FILE_NAME, "a");
    if (f == NULL) {
        printf("Cannot open file\n");
        return;
    }
    printf("Enter ID: ");
    scanf("%d", &e.id);
    printf("Enter name: ");
    scanf("%49s", e.name);
    printf("Enter salary: ");
    scanf("%f", &e.salary);
    fprintf(f, "%d %s %.2f\n", e.id, e.name, e.salary);
    fclose(f);
    printf("Employee added.\n");
}

void viewAll() {
    struct Employee e;
    FILE *f = fopen(FILE_NAME, "r");
    if (f == NULL) {
        printf("No records found.\n");
        return;
    }
    printf("\nID\tName\t\tSalary\n");
    while (fscanf(f, "%d %49s %f", &e.id, e.name, &e.salary) == 3)
        printf("%d\t%-10s\t%.2f\n", e.id, e.name, e.salary);
    fclose(f);
}

void searchEmployee() {
    struct Employee e;
    int id, found = 0;
    FILE *f = fopen(FILE_NAME, "r");
    if (f == NULL) {
        printf("No records found.\n");
        return;
    }
    printf("Enter ID to search: ");
    scanf("%d", &id);
    while (fscanf(f, "%d %49s %f", &e.id, e.name, &e.salary) == 3) {
        if (e.id == id) {
            printf("Found: %d %s %.2f\n", e.id, e.name, e.salary);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Employee not found.\n");
    fclose(f);
}

void updateSalary() {
    struct Employee e;
    int id, found = 0;
    float newSalary;
    FILE *f = fopen(FILE_NAME, "r");
    FILE *t = fopen(TEMP_FILE, "w");
    if (f == NULL || t == NULL) {
        printf("File error.\n");
        return;
    }
    printf("Enter ID to update: ");
    scanf("%d", &id);
    printf("Enter new salary: ");
    scanf("%f", &newSalary);
    while (fscanf(f, "%d %49s %f", &e.id, e.name, &e.salary) == 3) {
        if (e.id == id) {
            e.salary = newSalary;
            found = 1;
        }
        fprintf(t, "%d %s %.2f\n", e.id, e.name, e.salary);
    }
    fclose(f);
    fclose(t);
    remove(FILE_NAME);
    rename(TEMP_FILE, FILE_NAME);
    if (found)
        printf("Salary updated.\n");
    else
        printf("Employee not found.\n");
}

void removeEmployee() {
    struct Employee e;
    int id, found = 0;
    FILE *f = fopen(FILE_NAME, "r");
    FILE *t = fopen(TEMP_FILE, "w");
    if (f == NULL || t == NULL) {
        printf("File error.\n");
        return;
    }
    printf("Enter ID to remove: ");
    scanf("%d", &id);
    while (fscanf(f, "%d %49s %f", &e.id, e.name, &e.salary) == 3) {
        if (e.id == id)
            found = 1;
        else
            fprintf(t, "%d %s %.2f\n", e.id, e.name, e.salary);
    }
    fclose(f);
    fclose(t);
    remove(FILE_NAME);
    rename(TEMP_FILE, FILE_NAME);
    if (found)
        printf("Employee removed.\n");
    else
        printf("Employee not found.\n");
}

int main() {
    int choice;
    do {
        printf("\n--- Employee Payroll ---\n");
        printf("1. Add employee\n");
        printf("2. View all\n");
        printf("3. Search by ID\n");
        printf("4. Update salary\n");
        printf("5. Remove employee\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addEmployee(); break;
            case 2: viewAll(); break;
            case 3: searchEmployee(); break;
            case 4: updateSalary(); break;
            case 5: removeEmployee(); break;
            case 6: printf("Bye.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 6);
    return 0;
}
