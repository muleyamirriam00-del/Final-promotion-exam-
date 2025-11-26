#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_USERS 100
#define MAX_NAME_LENGTH 50
#define MAX_ACCOUNT_NUMBER_LENGTH 20
#define MAX_PASSWORD_LENGTH 20

typedef struct {
    char fullName[MAX_NAME_LENGTH];
    char accountNumber[MAX_ACCOUNT_NUMBER_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    float balance;
} User;

User users[MAX_USERS];
int userCount = 0;

void displayMenu() {
    printf("1. Create Account\n");
    printf("2. Login\n");
    printf("3. Exit\n");
}

void displayUserMenu() {
    printf("1. Deposit\n");
    printf("2. Withdraw\n");
    printf("3. Transfer\n");
    printf("4. Change Password\n");
    printf("5. Display Account Details\n");
    printf("6. Logout\n");
}

void createAccount() {
    if (userCount < MAX_USERS) {
        User newUser;
        printf("Enter full name: ");
        scanf("%s", newUser.fullName);
        printf("Enter account number: ");
        scanf("%s", newUser.accountNumber);
        printf("Enter password: ");
        char password[MAX_PASSWORD_LENGTH];
        scanf("%s", password);
        strcpy(newUser.password, password);
        printf("Enter initial deposit: ");
        scanf("%f", &newUser.balance);
        users[userCount] = newUser;
        userCount++;
        printf("Account created successfully!\n");
    } else {
        printf("Maximum user limit reached!\n");
    }
}

int login() {
    char accountNumber[MAX_ACCOUNT_NUMBER_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter account number: ");
    scanf("%s", accountNumber);
    printf("Enter password: ");
    scanf("%s", password);
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].accountNumber, accountNumber) == 0 && strcmp(users[i].password, password) == 0) {
            return i;
        }
    }
    return -1;
}

void deposit(int userIndex) {
    float amount;
    printf("Enter amount to deposit: ");
    scanf("%f", &amount);
    users[userIndex].balance += amount;
    printf("Deposit successful!\n");
}

void withdraw(int userIndex) {
    float amount;
    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);
    if (amount > users[userIndex].balance) {
        printf("Insufficient balance!\n");
    } else {
        users[userIndex].balance -= amount;
        printf("Withdrawal successful!\n");
    }
}

void transfer(int userIndex) {
    char recipientAccountNumber[MAX_ACCOUNT_NUMBER_LENGTH];
    float amount;
    printf("Enter recipient's account number: ");
    scanf("%s", recipientAccountNumber);
    printf("Enter amount to transfer: ");
    scanf("%f", &amount);
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].accountNumber, recipientAccountNumber) == 0 && i != userIndex) {
            if (amount > users[userIndex].balance) {
                printf("Insufficient balance!\n");
            } else {
                users[userIndex].balance -= amount;
                users[i].balance += amount;
                printf("Transfer successful!\n");
            }
            return;
        }
    }
    printf("Recipient not found!\n");
}

void changePassword(int userIndex) {
    char oldPassword[MAX_PASSWORD_LENGTH];
    char newPassword[MAX_PASSWORD_LENGTH];
    printf("Enter old password: ");
    scanf("%s", oldPassword);
    if (strcmp(users[userIndex].password, oldPassword) == 0) {
        printf("Enter new password: ");
        scanf("%s", newPassword);
        strcpy(users[userIndex].password, newPassword);
        printf("Password changed successfully!\n");
    } else {
        printf("Invalid old password!\n");
    }
}

void displayAccountDetails(int userIndex) {
    printf("Account Holder: %s\n", users[userIndex].fullName);
    printf("Account Number: %s\n", users[userIndex].accountNumber);
    printf("Current Balance: %.2f\n", users[userIndex].balance);
}

int main() {
    int loggedIn = -1;

    while (1) {
        if (loggedIn == -1) {
            displayMenu();
            int choice;
            scanf("%d", &choice);
            switch (choice) {
                case 1:
                    createAccount();
                    break;
                case 2:
                    loggedIn = login();
                    if (loggedIn == -1) {
                        printf("Invalid credentials!\n");
                    } else {
                        printf("Login successful!\n");
                    }
                    break;
                case 3:
                    return 0;
                default:
                    printf("Invalid choice!\n");
            }
        } else {
            displayUserMenu();
            int choice;
            scanf("%d", &choice);
            switch (choice) {
                case 1:
                    deposit(loggedIn);
                    break;
                case 2:
                    withdraw(loggedIn);
                    break;
                case 3:
                    transfer(loggedIn);
                    break;
                case 4:
                    changePassword(loggedIn);
                    break;
                case 5:
                    displayAccountDetails(loggedIn);
                    break;
                case 6:
                    loggedIn = -1;
                    printf("Logged out successfully!\n");
                    break;
                default:
                    printf("Invalid choice!\n");
            }
        }
    }

    return 0;
}