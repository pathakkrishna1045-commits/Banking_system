#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

void createAccount() {
    struct Account acc;
    FILE *fp = fopen("accounts.txt", "a");

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accNo);

    printf("Enter Name: ");
    scanf("%s", acc.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fprintf(fp, "%d %s %.2f\n", acc.accNo, acc.name, acc.balance);
    fclose(fp);

    printf("\nAccount Created Successfully!\n");
}

void deposit() {
    int accNo;
    float amount;
    struct Account acc;
    FILE *fp = fopen("accounts.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    while (fscanf(fp, "%d %s %f", &acc.accNo, acc.name, &acc.balance) != EOF) {
        if (acc.accNo == accNo) {
            printf("Enter Amount to Deposit: ");
            scanf("%f", &amount);
            acc.balance += amount;
            printf("Deposit Successful!\n");
        }
        fprintf(temp, "%d %s %.2f\n", acc.accNo, acc.name, acc.balance);
    }

    fclose(fp);
    fclose(temp);

    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");
}

void withdraw() {
    int accNo;
    float amount;
    struct Account acc;
    FILE *fp = fopen("accounts.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    while (fscanf(fp, "%d %s %f", &acc.accNo, acc.name, &acc.balance) != EOF) {
        if (acc.accNo == accNo) {
            printf("Enter Amount to Withdraw: ");
            scanf("%f", &amount);
            if (amount <= acc.balance) {
                acc.balance -= amount;
                printf("Withdrawal Successful!\n");
            } else {
                printf("Insufficient Balance!\n");
            }
        }
        fprintf(temp, "%d %s %.2f\n", acc.accNo, acc.name, acc.balance);
    }

    fclose(fp);
    fclose(temp);

    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");
}

void checkBalance() {
    int accNo;
    struct Account acc;
    FILE *fp = fopen("accounts.txt", "r");

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    int found = 0;
    while (fscanf(fp, "%d %s %f", &acc.accNo, acc.name, &acc.balance) != EOF) {
        if (acc.accNo == accNo) {
            printf("\nAccount Holder: %s\nBalance: %.2f\n", acc.name, acc.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account Not Found!\n");

    fclose(fp);
}

void displayAll() {
    struct Account acc;
    FILE *fp = fopen("accounts.txt", "r");

    printf("\n---- All Accounts ----\n");
    while (fscanf(fp, "%d %s %f", &acc.accNo, acc.name, &acc.balance) != EOF) {
        printf("Acc No: %d | Name: %s | Balance: %.2f\n",
               acc.accNo, acc.name, acc.balance);
    }

    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n\n====== Simple Banking System ======\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Check Balance\n");
        printf("5. Display All Accounts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: checkBalance(); break;
            case 5: displayAll(); break;
            case 6: exit(0);
            default: printf("Invalid Choice!\n");
        }
    }

    return 0;
}
