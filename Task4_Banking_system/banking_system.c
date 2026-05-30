#include <stdio.h>
#include <stdlib.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

void createAccount() {
    FILE *fp = fopen("accounts.dat", "ab");
    struct Account a;

    printf("Enter Account Number: ");
    scanf("%d", &a.accNo);

    printf("Enter Account Holder Name: ");
    scanf(" %[^\n]", a.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    fwrite(&a, sizeof(a), 1, fp);
    fclose(fp);

    printf("\nAccount Created Successfully!\n");
}

void displayAccounts() {
    FILE *fp = fopen("accounts.dat", "rb");
    struct Account a;

    printf("\n--- All Accounts ---\n");

    while (fread(&a, sizeof(a), 1, fp)) {
        printf("\nAccount No: %d", a.accNo);
        printf("\nName: %s", a.name);
        printf("\nBalance: %.2f\n", a.balance);
    }

    fclose(fp);
}

void depositMoney() {
    FILE *fp = fopen("accounts.dat", "rb+");
    struct Account a;
    int accNo;
    float amount;
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Deposit Amount: ");
    scanf("%f", &amount);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == accNo) {
            a.balance += amount;

            fseek(fp, -sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);

            printf("\nAmount Deposited Successfully!\n");
            printf("Updated Balance: %.2f\n", a.balance);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nAccount Not Found!\n");

    fclose(fp);
}

void withdrawMoney() {
    FILE *fp = fopen("accounts.dat", "rb+");
    struct Account a;
    int accNo;
    float amount;
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Withdrawal Amount: ");
    scanf("%f", &amount);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == accNo) {

            if (amount > a.balance) {
                printf("\nInsufficient Balance!\n");
            } else {
                a.balance -= amount;

                fseek(fp, -sizeof(a), SEEK_CUR);
                fwrite(&a, sizeof(a), 1, fp);

                printf("\nWithdrawal Successful!\n");
                printf("Remaining Balance: %.2f\n", a.balance);
            }

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nAccount Not Found!\n");

    fclose(fp);
}

void checkBalance() {
    FILE *fp = fopen("accounts.dat", "rb");
    struct Account a;
    int accNo;
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == accNo) {
            printf("\nAccount Holder: %s", a.name);
            printf("\nCurrent Balance: %.2f\n", a.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nAccount Not Found!\n");

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n================================");
        printf("\n BANKING MANAGEMENT SYSTEM");
        printf("\n================================");
        printf("\n1. Create Account");
        printf("\n2. Deposit Money");
        printf("\n3. Withdraw Money");
        printf("\n4. Check Balance");
        printf("\n5. Display All Accounts");
        printf("\n6. Exit");

        printf("\n\nEnter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                checkBalance();
                break;

            case 5:
                displayAccounts();
                break;

            case 6:
                printf("\nThank You!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 6);

    return 0;
}