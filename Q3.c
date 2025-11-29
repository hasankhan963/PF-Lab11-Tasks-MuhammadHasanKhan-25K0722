#include <stdio.h>
#include <string.h>

struct Employee
{
    int empID, joiningYear, experience;
    char name[50], department[20], designation[20], phone[15], email[50];
    float salary;
};

void inputEmployees(struct Employee emp[], int *n)
{
    printf("Enter number of employees: ");
    scanf("%d", n);

    for (int i = 0; i < *n; i++)
    {
        printf("\n--Employee %d--\n", i + 1);
        printf("Enter Employee ID: ");
        scanf("%d", &emp[i].empID);
        printf("Enter Name: ");
        scanf(" %[^\n]s", emp[i].name);

        printf("Select Department (IT / HR / Finance / Marketing / Operations): ");
        scanf(" %[^\n]s", emp[i].department);

        printf("Select Designation (Intern / Junior / Senior / Manager / Director): ");
        scanf(" %[^\n]s", emp[i].designation);

        printf("Enter Salary: ");
        scanf("%f", &emp[i].salary);

        printf("Enter Year of Joining: ");
        scanf("%d", &emp[i].joiningYear);

        printf("Enter Phone Number: ");
        scanf(" %[^\n]s", emp[i].phone);

        printf("Enter Email: ");
        scanf(" %[^\n]s", emp[i].email);
    }
}

void calcExp(struct Employee emp[], int n)
{
    int currentYear;
    printf("Enter current year for experience calculation: ");
    scanf("%d", &currentYear);

    for (int i = 0; i < n; i++)
        emp[i].experience = currentYear - emp[i].joiningYear;
}

void displayEmployee(struct Employee e)
{
    printf("\n--------------------------------\n");
    printf("ID:              %d\n", e.empID);
    printf("Name:            %s\n", e.name);
    printf("Department:      %s\n", e.department);
    printf("Designation:     %s\n", e.designation);
    printf("Salary:          %.2f\n", e.salary);
    printf("Year of Joining: %d\n", e.joiningYear);
    printf("Experience:      %d years\n", e.experience);
    printf("Phone:           %s\n", e.phone);
    printf("Email:           %s\n", e.email);
    printf("--------------------------------\n");
}

void deptSalaryStats(struct Employee emp[], int n)
{
    char departments[5][20] = {"IT", "HR", "Finance", "Marketing", "Operations"};

    for (int d = 0; d < 5; d++)
    {
        char *dept = departments[d];
        int count = 0;
        float sum = 0, max = 0, min = 1e9;

        for (int i = 0; i < n; i++)
        {
            if (strcasecmp(emp[i].department, dept) == 0)
            {
                sum += emp[i].salary;
                if (emp[i].salary > max)
                    max = emp[i].salary;
                if (emp[i].salary < min)
                    min = emp[i].salary;
                count++;
            }
        }

        if (count == 0)
            printf("\nNo employees in %s department.\n", dept);
        else
            printf("\nDepartment:        %s\n", dept);
        printf("Number of Employees: %d\n", count);
        printf("Average Salary:      %.2f\n", sum / count);
        printf("Maximum Salary:      %.2f\n", max);
        printf("Minimum Salary:      %.2f\n", min);
    }
}

void annualAppraisal(struct Employee emp[], int n)
{
    for (int i = 0; i < n; i++)
    {
        int performance;
        printf("\nEnter performance rating for %s (1=poor, 5=excellent): ", emp[i].name);
        scanf("%d", &performance);

        if (performance < 1)
            performance = 1;
        if (performance > 5)
            performance = 5;

        // Map 1–5 performance to 5–15% increment
        float percent = 5 + (performance - 1) * 2.5; // 1 -> 5%, 5 -> 15%
        emp[i].salary += emp[i].salary * (percent / 100.0);

        printf("Performance rating: %d -> Salary increment: %.2f%%\n", performance, percent);
        printf("New Salary for %s: %.2f\n", emp[i].name, emp[i].salary);
    }
}

void searchByDept(struct Employee emp[], int n)
{
    char dept[20];
    printf("\nEnter department to search: ");
    scanf(" %[^\n]s", dept);

    int found = 0;
    for (int i = 0; i < n; i++)
        if (strcasecmp(emp[i].department, dept) == 0)
        {
            displayEmployee(emp[i]);
            found = 1;
        }
    if (!found)
        printf("No employees found in %s.\n", dept);
}

void searchByDesignation(struct Employee emp[], int n)
{
    char desig[20];
    printf("\nEnter designation to search: ");
    scanf(" %[^\n]s", desig);

    int found = 0;
    for (int i = 0; i < n; i++)
        if (strcasecmp(emp[i].designation, desig) == 0)
        {
            displayEmployee(emp[i]);
            found = 1;
        }
    if (!found)
        printf("No employees with designation %s.\n", desig);
}

void searchByExperience(struct Employee emp[], int n)
{
    int exp;
    printf("\nEnter minimum years of experience to search: ");
    scanf("%d", &exp);

    int found = 0;
    for (int i = 0; i < n; i++)
        if (emp[i].experience >= exp)
        {
            displayEmployee(emp[i]);
            found = 1;
        }
    if (!found)
        printf("No employees with %d or more years of experience.\n", exp);
}

void promotionEligible(struct Employee emp[], int n)
{
    printf("\nEmployees eligible for promotion (>3 years in current role):\n");
    int found = 0;
    for (int i = 0; i < n; i++)
    {
        if (emp[i].experience > 3)
        {
            displayEmployee(emp[i]);
            found = 1;
        }
    }
    if (!found)
        printf("No employees eligible for promotion.\n");
}

int main()
{
    struct Employee emp[100];
    int n, choice;

    printf("\n\t~~~EMPLOYEE RECORD SYSTEM~~~\n");

    inputEmployees(emp, &n);
    printf("\n");
    calcExp(emp, n);

    do
    {
        printf("\n---MENU---\n");
        printf("1. Display all employees\n2. Department-wise salary stats (all departments)\n3. Annual appraisal\n4. Search by Department\n5. Search by Designation\n6. Search by Experience\n7. Show employees eligible for promotion\n0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            for (int i = 0; i < n; i++)
                displayEmployee(emp[i]);
            break;
        case 2:
            deptSalaryStats(emp, n);
            break;
        case 3:
            annualAppraisal(emp, n);
            break;
        case 4:
            searchByDept(emp, n);
            break;
        case 5:
            searchByDesignation(emp, n);
            break;
        case 6:
            searchByExperience(emp, n);
            break;
        case 7:
            promotionEligible(emp, n);
            break;
        case 0:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
