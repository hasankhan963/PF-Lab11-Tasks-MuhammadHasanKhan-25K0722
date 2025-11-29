#include <stdio.h>
#include <string.h>

struct Student
{
    char name[50], grade[3];
    int roll;
    float marks[3], percentage;
};

void input(struct Student st[], int *n)
{
    printf("Enter number of students: ");
    scanf("%d", n);

    for (int i = 0; i < *n; i++)
    {
        printf("\n--Student %d--\n", i + 1);
        printf("Enter name: ");
        scanf(" %[^\n]s", st[i].name);
        printf("Enter roll number: ");
        scanf("%d", &st[i].roll);

        for (int j = 0; j < 3; j++)
        { // validate
            while (1)
            {
                printf("Enter marks in subject %d (0-100): ", j + 1);
                scanf("%f", &st[i].marks[j]);
                if (st[i].marks[j] >= 0 && st[i].marks[j] <= 100)
                    break;
                printf("Invalid! Marks must be between 0–100.\n");
            }
        }
        Pct_Grade(&st[i]);
    }
}

void Pct_Grade(struct Student *s)
{
    float total = s->marks[0] + s->marks[1] + s->marks[2];
    s->percentage = (total / (3 * 100.0)) * 100;

    if (s->percentage >= 90)
        strcpy(s->grade, "A+");
    else if (s->percentage >= 80)
        strcpy(s->grade, "A");
    else if (s->percentage >= 70)
        strcpy(s->grade, "B+");
    else if (s->percentage >= 60)
        strcpy(s->grade, "B");
    else if (s->percentage >= 50)
        strcpy(s->grade, "C");
    else
        strcpy(s->grade, "F");
}

void searchByGrade(struct Student st[], int n)
{
    char g[3];
    printf("\n---SEARCH STUDENT BY GRADE---\n");
    printf("Enter grade to search: ");
    scanf("%s", g);

    int found = 0;
    for (int i = 0; i < n; i++)
    {
        if (strcasecmp(g, st[i].grade) == 0)
        {
            displayStudent(st[i]);
            found = 1;
        }
    }
    if (!found)
        printf("\nNo student with grade %s found.\n", g);
}

void classAverage(struct Student st[], int n)
{
    float sum = 0;
    printf("\n---CLASS AVERAGE---\n");
    for (int i = 0; i < n; i++)
        sum += st[i].percentage;

    float avg = sum / n;
    printf("\nClass Average: %.2f\n", avg);

    printf("\n--Students ABOVE average--\n");
    for (int i = 0; i < n; i++)
    {
        if (st[i].percentage > avg)
            displayStudent(st[i]);
    }

    printf("\n--Students BELOW average--\n");
    for (int i = 0; i < n; i++)
    {
        if (st[i].percentage < avg)
            displayStudent(st[i]);
    }
}

void searchByRoll(struct Student st[], int n)
{
    int r;
    printf("\n---SEARCH STUDENT BY ROLL NUMBER---\n");
    printf("Enter roll number: ");
    scanf("%d", &r);

    for (int i = 0; i < n; i++)
    {
        if (st[i].roll == r)
        {
            displayStudent(st[i]);
            return;
        }
    }
    printf("\nStudent not found!\n");
}

void searchByName(struct Student st[], int n)
{
    char name[50];
    printf("\n---SEARCH STUDENT BY NAME---\n");
    printf("Enter name: ");
    scanf(" %[^\n]s", name);

    for (int i = 0; i < n; i++)
    {
        if (strcasecmp(name, st[i].name) == 0)
        {
            displayStudent(st[i]);
            return;
        }
    }
    printf("\nStudent not found!\n");
}

void sortByPercentage(struct Student st[], int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
        {
            if (st[i].percentage < st[j].percentage)
            {
                struct Student temp = st[i];
                st[i] = st[j];
                st[j] = temp;
            }
        }
}

void displayRank(struct Student st[], int n)
{
    sortByPercentage(st, n);
    printf("\n---STUDENT RANKING---\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d. %s (%.2f%% - %s)\n", i + 1, st[i].name, st[i].percentage, st[i].grade);
    }
}

void displayStudent(struct Student s)
{
    printf("\n--------------------------------\n");
    printf("Name:       %s\n", s.name);
    printf("Roll:       %d\n", s.roll);
    printf("Marks:      %.1f | %.1f | %.1f\n", s.marks[0], s.marks[1], s.marks[2]);
    printf("Percentage: %.2f\n", s.percentage);
    printf("Grade:      %s\n", s.grade);
    printf("--------------------------------\n");
}

int main()
{
    struct Student students[100];
    int n;
    int choice;

    printf("\n\t~~~STUDENT RECORD SYSTEM~~~\n");

    printf("\n---INPUT---\n");
    input(students, &n);

    do
    {
        printf("\n---MENU---\n");
        printf("1. Search by Roll Number\n");
        printf("2. Search by Name\n");
        printf("3. Find Students by Grade\n");
        printf("4. Show Class Average\n");
        printf("5. Display Ranking\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            searchByRoll(students, n);
            break;
        case 2:
            searchByName(students, n);
            break;
        case 3:
            searchByGrade(students, n);
            break;
        case 4:
            classAverage(students, n);
            break;
        case 5:
            displayRank(students, n);
            break;
        case 0:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid option!\n");
        }

    } while (choice != 0);

    return 0;
}
