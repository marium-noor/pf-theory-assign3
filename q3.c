#include <stdio.h>
#include <string.h>

struct employee {
    int id;
    char name[50];
    char designation[50];
    int salary;
};

void displayEmployees(struct employee e[], int n);
void findHighestSalary(struct employee e[], int n);
void searchEmployee(struct employee e[], int n);

int main() {
    int n;

    printf("Enter number of employees:\n");
    scanf("%d", &n);

    struct employee e[n];

    for (int i = 0; i < n; i++) {
        printf("Enter id of employee %d: ", i + 1);
        scanf("%d", &e[i].id);

        printf("Enter name of employee %d: ", i + 1);
        scanf(" %[^\n]", e[i].name);

        printf("Enter designation of employee %d: ", i + 1);
        scanf(" %[^\n]", e[i].designation);

        printf("Enter salary of employee %d: ", i + 1);
        scanf("%d", &e[i].salary);
    }

    displayEmployees(e, n);
    findHighestSalary(e, n);
    searchEmployee(e, n);

    return 0;
}

void displayEmployees(struct employee e[], int n) {
    printf("\n%-10s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-10d %-20s %-20s %-10d\n",
               e[i].id,
               e[i].name,
               e[i].designation,
               e[i].salary);
    }
}

void findHighestSalary(struct employee e[], int n) {
    struct employee highest = e[0];

    for (int i = 0; i < n; i++) {
        if (e[i].salary > highest.salary) {
            highest = e[i];
        }
    }

    printf("Employee with highest salary is: %s\n", highest.name);
}

void searchEmployee(struct employee e[], int n) {
    int searchId;
    char searchName[50];
    char searchType;

    printf("Do you want to search by name (N/n) OR id (I/i)?\n");
    scanf(" %c", &searchType);

    if (searchType == 'i' || searchType == 'I') {
        printf("Enter the id of employee you want to search: ");
        scanf("%d", &searchId);

        for (int i = 0; i < n; i++) {
            if (searchId == e[i].id) {
                printf("Employee found with id: %d\n", searchId);
                printf("Name: %s\n", e[i].name);
            }
        }
    } 
    else if (searchType == 'n' || searchType == 'N') {
        printf("Enter the name of employee you want to search: ");

        for (int i = 0; i < n; i++) {
            if (strcmp(searchName, e[i].name) == 0) {
                printf("Employee found with name: %s\n", searchName);
                printf("Name: %s\n", e[i].name);
            }
        }
    }
}
