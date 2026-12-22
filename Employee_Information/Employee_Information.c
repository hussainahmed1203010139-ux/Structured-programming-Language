#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <errno.h>

#define MAX_EMPLOYEES 100

struct Organisation {
    char name[50];
    char location[100];
    char owner[100];
    int totalEmployees;
};

struct Employee {
    int id;
    char name[100];
    char department[50];
    float salary;
};

struct Organisation org;
struct Employee emp[MAX_EMPLOYEES];
int empCount = 0;
int organisationEntered = 0;

void readText(const char *prompt, char *text, int size) {
    int c;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(text, size, stdin)) exit(0);
        if (strchr(text, '\n')) {
            text[strcspn(text, "\n")] = '\0';
        } else {
            c = getchar();
            if (c != '\n' && c != EOF) {
                while ((c = getchar()) != '\n' && c != EOF) {}
                puts("Input too long. Try again.");
                continue;
            }
        }
        if (text[0] != '\0') return;
        puts("Input cannot be empty.");
    }
}

int readInt(const char *prompt, int minimum) {
    char line[100], *end;
    long value;
    for (;;) {
        readText(prompt, line, sizeof line);
        errno = 0;
        value = strtol(line, &end, 10);
        if (!errno && end != line && *end == '\0' &&
            value >= minimum && value <= INT_MAX) return (int)value;
        puts("Invalid number. Try again.");
    }
}

float readSalary(void) {
    char line[100], *end;
    float value;
    for (;;) {
        readText("Salary          : ", line, sizeof line);
        errno = 0;
        value = strtof(line, &end);
        if (!errno && end != line && *end == '\0' &&
            isfinite(value) && value >= 0) return value;
        puts("Invalid salary. Try again.");
    }
}

void inputOrganisation(void) {
    readText("Organisation Name : ", org.name, sizeof org.name);
    readText("Location          : ", org.location, sizeof org.location);
    readText("Owner             : ", org.owner, sizeof org.owner);
    org.totalEmployees = readInt("Total Employees   : ", empCount);
    organisationEntered = 1;
}

void inputEmployee(void) {
    int i, id;
    if (empCount >= MAX_EMPLOYEES) {
        puts("Employee limit reached!");
        return;
    }
    if (!organisationEntered) {
        puts("Enter organisation details first.");
        return;
    }
    if (empCount >= org.totalEmployees) {
        puts("Declared staff limit reached. Update organisation details first.");
        return;
    }
    id = readInt("Employee ID     : ", 1);
    for (i = 0; i < empCount; i++) {
        if (emp[i].id == id) {
            puts("Employee ID already exists.");
            return;
        }
    }
    emp[empCount].id = id;
    readText("Employee Name   : ", emp[empCount].name, sizeof emp[empCount].name);
    readText("Department      : ", emp[empCount].department, sizeof emp[empCount].department);
    emp[empCount].salary = readSalary();
    empCount++;
    puts("\nEmployee added successfully!");
}

void showOrganisation(void) {
    if (!organisationEntered) {
        puts("No organisation details found.");
        return;
    }
    printf("\n--- Organisation Details ---\n");
    printf("Name        : %s\n", org.name);
    printf("Location    : %s\n", org.location);
    printf("Owner       : %s\n", org.owner);
    printf("Total Staff : %d\n", org.totalEmployees);
    printf("Added Staff : %d\n", empCount);
}

void showEmployees(void) {
    int i;
    if (empCount == 0) {
        puts("\nNo employee record found.");
        return;
    }
    puts("\n--- Employee List ---");
    printf("%-12s %-25s %-20s %s\n", "ID", "NAME", "DEPARTMENT", "SALARY");
    for (i = 0; i < empCount; i++) {
        printf("%-12d %-25s %-20s %.2f\n", emp[i].id, emp[i].name,
               emp[i].department, emp[i].salary);
    }
}

int main(void) {
    int choice;
    do {
        puts("\n===== Organisation Management System =====");
        puts("1. Enter Organisation Details");
        puts("2. Add Employee");
        puts("3. Show Organisation Details");
        puts("4. Show Employee List");
        puts("0. Exit");
        choice = readInt("Enter your choice: ", 0);
        switch (choice) {
            case 1: inputOrganisation(); break;
            case 2: inputEmployee(); break;
            case 3: showOrganisation(); break;
            case 4: showEmployees(); break;
            case 0: puts("Farewell!"); break;
            default: puts("Invalid choice!");
        }
    } while (choice != 0);
    return 0;
}
