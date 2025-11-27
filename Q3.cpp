#include <stdio.h>
#include <string.h>

struct Employeeinfo {
    int employeeid;
    char employeename[50];
    char designation[50];
    float salary;
};

void displayemployeeinfo(struct Employeeinfo emp[], int numemployee) {
    for (int i = 0; i < numemployee; i++) {
        printf("The name of the Employee is: %s\n", emp[i].employeename);
        printf("The employee id is: %d\n", emp[i].employeeid);
        printf("The designation of the employee is: %s\n", emp[i].designation);
        printf("The salary of the employee is: %.2f\n\n", emp[i].salary);
    }
}

void findHighestSalary(struct Employeeinfo emp[], int numemployee) {
    int highestindex = 0;

    for (int i = 1; i < numemployee; i++) {
        if (emp[i].salary > emp[highestindex].salary) {
            highestindex = i;
        }
    }

    printf("The Employee with the highest salary is %s with id=%d and designation %s and salary %.2f\n",
           emp[highestindex].employeename,
           emp[highestindex].employeeid,
           emp[highestindex].designation,
           emp[highestindex].salary);
}

void searchEmployee(struct Employeeinfo emp[], int numemployee) {
    int userchoice;

    printf("Searching of employee can be done by employee name or by employee id:\n");
    printf("Enter 1 for searching by id and 2 for searching by name:\n");
    scanf("%d", &userchoice);

    if (userchoice == 1) {
        int id;
        printf("Enter id:\n");
        scanf("%d", &id);

        for (int i = 0; i < numemployee; i++) {
            if (emp[i].employeeid == id) {
                printf("Employee found!\n");
                printf("Employee's name is %s, id is %d, designation is %s, salary is %.2f\n",
                       emp[i].employeename, emp[i].employeeid, emp[i].designation, emp[i].salary);
                return;
            }
        }
        printf("Employee not found.\n");
    }

    else if (userchoice == 2) {
        char searchname[50];
        printf("Enter name to search:\n");
        scanf("%s", searchname);

        for (int i = 0; i < numemployee; i++) {
            if (strcmp(emp[i].employeename, searchname) == 0) {
                printf("Employee found!\n");
                printf("Employee's name is %s, id is %d, designation is %s, salary is %.2f\n",
                       emp[i].employeename, emp[i].employeeid, emp[i].designation, emp[i].salary);
                return;
            }
        }
        printf("Employee not found.\n");
    }
}

void givebonus(struct Employeeinfo emp[], int numemployee, float thresholdsalary) {
    for (int i = 0; i < numemployee; i++) {
        if (emp[i].salary < thresholdsalary) {
            emp[i].salary = emp[i].salary + (emp[i].salary * 0.10);
            printf("Bonus applied to %s\n", emp[i].employeename);
        }
    }
}

int main() {
    int numemployee;
    printf("Enter the number of employees:\n");
    scanf("%d", &numemployee);

    struct Employeeinfo emp[numemployee];

    for (int i = 0; i < numemployee; i++) {
        printf("\nEnter details for Employee %d:\n", i + 1);

        printf("ID: ");
        scanf("%d", &emp[i].employeeid);

        printf("Name: ");
        scanf("%s", emp[i].employeename);

        printf("Designation: ");
        scanf("%s", emp[i].designation);

        printf("Salary: ");
        scanf("%f", &emp[i].salary);
    }

    displayemployeeinfo(emp, numemployee);

    findHighestSalary(emp, numemployee);

    searchEmployee(emp, numemployee);

    float thresholdsalary = 50000;
    givebonus(emp, numemployee, thresholdsalary);

    displayemployeeinfo(emp, numemployee);

    return 0;
}

