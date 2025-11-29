#include <stdio.h>
#include <string.h>

struct Transaction
{
    char type[12], date[20];
};

struct Account
{
    char name[50], creationDate[20], lastTransDate[20];
    int accNo, type, transCount;
    float balance, interestRate, minBalance;
    struct Transaction history[100];
};

void configAcc(struct Account *a)
{
    if (a->type == 1)
    {
        a->interestRate = 0.04;
        a->minBalance = 1000;
    }
    else if (a->type == 2)
    {
        a->interestRate = 0.0;
        a->minBalance = 5000;
    }
    else if (a->type == 3)
    {
        a->interestRate = 0.07;
        a->minBalance = 10000;
    }
}

void addTrans(struct Account *a, char *type, char *date)
{
    strcpy(a->history[a->transCount].type, type);
    strcpy(a->history[a->transCount].date, date);
    strcpy(a->lastTransDate, date);
    a->transCount++;
}

void inputAcc(struct Account acc[], int *n)
{
    printf("Enter number of accounts: ");
    scanf("%d", n);

    for (int i = 0; i < *n; i++)
    {
        printf("\n--Account %d--\n", i + 1);
        printf("Enter name: ");
        scanf(" %[^\n]s", acc[i].name);

        printf("Enter account number: ");
        scanf("%d", &acc[i].accNo);

        printf("Select account type: 1-Savings, 2-Current, 3-Fixed Deposit\n");
        scanf("%d", &acc[i].type);

        configAcc(&acc[i]);

        while (1)
        {
            printf("Enter initial deposit (minimum %.2f): ", acc[i].minBalance);
            scanf("%f", &acc[i].balance);
            if (acc[i].balance >= acc[i].minBalance)
                break;
            printf("Invalid! Minimum balance is %.2f\n", acc[i].minBalance);
        }

        printf("Enter account creation date (DD-MM-YYYY): ");
        scanf(" %[^\n]s", acc[i].creationDate);

        printf("Enter last transaction date (DD-MM-YYYY): ");
        scanf(" %[^\n]s", acc[i].lastTransDate);

        acc[i].transCount = 0;
        addTrans(&acc[i], "Deposit", acc[i].lastTransDate);
    }
}

void displayAccount(struct Account a)
{
    printf("\n--------------------------------\n");
    printf("Name:                  %s\n", a.name);
    printf("Account No:            %d\n", a.accNo);
    printf("Type:                  %s\n", (a.type == 1) ? "Savings" : (a.type == 2) ? "Current":"Fixed Deposit");
    printf("Balance:               %.2f\n", a.balance);
    printf("Interest Rate:         %.2f%%\n", a.interestRate * 100);
    printf("Minimum Balance:       %.2f\n", a.minBalance);
    printf("Creation Date:         %s\n", a.creationDate);
    printf("Last Transaction Date: %s\n", a.lastTransDate);

    printf("\n--Transaction History--\n");
    for (int i = 0; i < a.transCount; i++)
        printf("%s | %s\n", a.history[i].type, a.history[i].date);
    printf("--------------------------------\n");
}

void deposit(struct Account acc[], int n)
{
    int no;
    float amt;
    char date[20];
    printf("\n---DEPOSIT---\nEnter account number: ");
    scanf("%d", &no);

    for (int i = 0; i < n; i++)
    {
        if (acc[i].accNo == no)
        {
            printf("Enter deposit amount: ");
            scanf("%f", &amt);
            if (amt <= 0)
            {
                printf("Invalid amount!\n");
                return;
            }

            printf("Enter transaction date (DD-MM-YYYY): ");
            scanf(" %[^\n]s", date);

            acc[i].balance += amt;
            addTrans(&acc[i], "Deposit", date);

            printf("Deposit successful. New balance: %.2f\n", acc[i].balance);
            return;
        }
    }
    printf("Account not found!\n");
}

void withdraw(struct Account acc[], int n)
{
    int no;
    float amt;
    char date[20];
    printf("\n---WITHDRAW---\nEnter account number: ");
    scanf("%d", &no);

    for (int i = 0; i < n; i++)
    {
        if (acc[i].accNo == no)
        {
            printf("Enter withdrawal amount: ");
            scanf("%f", &amt);
            if (amt <= 0)
            {
                printf("Invalid amount!\n");
                return;
            }

            if (acc[i].balance - amt < acc[i].minBalance)
            {
                printf("Cannot withdraw. Minimum balance of %.2f must be maintained.\n", acc[i].minBalance);
                return;
            }

            printf("Enter transaction date (DD-MM-YYYY): ");
            scanf(" %[^\n]s", date);

            acc[i].balance -= amt;
            addTrans(&acc[i], "Withdrawal", date);

            printf("Withdrawal successful. New balance: %.2f\n", acc[i].balance);
            return;
        }
    }
    printf("Account not found!\n");
}

int main()
{
    struct Account accounts[100];
    int n, choice;

    printf("\n\t~~~BANK ACCOUNT MANAGEMENT SYSTEM~~~\n");

    printf("\n---INPUT ACCOUNTS---\n");
    inputAcc(accounts, &n);

    do
    {
        printf("\n---MENU---\n");
        printf("1. Deposit\n2. Withdraw\n3. Display Account\n0. Exit\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            deposit(accounts, n);
            break;
        case 2:
            withdraw(accounts, n);
            break;
        case 3:
        {
            int no;
            printf("Enter account number to display: ");
            scanf("%d", &no);
            for (int i = 0; i < n; i++)
                if (accounts[i].accNo == no)
                    displayAccount(accounts[i]);
        }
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
