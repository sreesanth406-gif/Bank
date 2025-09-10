#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Simple hash function for password (not secure, just for demo)
unsigned long hash(const char *str) {
    unsigned long h = 5381;
    int c;
    while ((c = *str++))
        h = ((h << 5) + h) + c;
    return h;
}

// Structure for account
typedef struct {
    int accountNo;
    char name[50];
    unsigned long passwordHash;
    double balance;
} Account;

#define DATAFILE "accounts.dat"

// Create new account
void createAccount() {
    FILE *fp = fopen(DATAFILE, "ab");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    Account acc;
    char password[30];

    printf("\nEnter account number: ");
    scanf("%d", &acc.accountNo);
    getchar(); // clear buffer

    printf("Enter account holder name: ");
    fgets(acc.name, sizeof(acc.name), stdin);
    acc.name[strcspn(acc.name, "\n")] = 0;

    printf("Set password: ");
    scanf("%s", password);
    acc.passwordHash = hash(password);

    acc.balance = 0.0;

    fwrite(&acc, sizeof(Account), 1, fp);
    fclose(fp);

    printf("Account created successfully!\n");
}

// Login and return account
int login(Account *acc) {
    FILE *fp = fopen(DATAFILE, "rb+");
    if (!fp) {
        printf("No accounts exist yet!\n");
        return 0;
    }

    int accNo;
    char password[30];
    unsigned long passHash;

    printf("\nEnter account number: ");
    scanf("%d", &accNo);
    printf("Enter password: ");
    scanf("%s", password);

    passHash = hash(password);

    while (fread(acc, sizeof(Account), 1, fp)) {
        if (acc->accountNo == accNo && acc->passwordHash == passHash) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    printf("Invalid account number or password!\n");
    return 0;
}

// Update account info in file
void updateAccount(Account *acc) {
    FILE *fp = fopen(DATAFILE, "rb+");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    Account temp;
    while (fread(&temp, sizeof(Account), 1, fp)) {
        if (temp.accountNo == acc->accountNo) {
            fseek(fp, -sizeof(Account), SEEK_CUR);
            fwrite(acc, sizeof(Account), 1, fp);
            break;
        }
    }
    fclose(fp);
}

// Deposit money
void deposit(Account *acc) {
    double amt;
    printf("Enter amount to deposit: ");
    scanf("%lf", &amt);
    if (amt > 0) {
        acc->balance += amt;
        updateAccount(acc);
        printf("Deposit successful! New Balance: %.2f\n", acc->balance);
    } else {
        printf("Invalid amount.\n");
    }
}

// Withdraw money
void withdraw(Account *acc) {
    double amt;
    printf("Enter amount to withdraw: ");
    scanf("%lf", &amt);
    if (amt > 0 && acc->balance >= amt) {
        acc->balance -= amt;
        updateAccount(acc);
        printf("Withdrawal successful! New Balance: %.2f\n", acc->balance);
    } else {
        printf("Insufficient balance or invalid amount.\n");
    }
}

// Balance inquiry
void balanceInquiry(Account *acc) {
    printf("Account Holder: %s\n", acc->name);
    printf("Balance: %.2f\n", acc->balance);
}

// Money transfer
void transfer(Account *acc) {
    int toAccNo;
    double amt;
    printf("Enter account number to transfer: ");
    scanf("%d", &toAccNo);
    printf("Enter amount: ");
    scanf("%lf", &amt);

    if (amt <= 0 || amt > acc->balance) {
        printf("Invalid amount or insufficient funds.\n");
        return;
    }

    FILE *fp = fopen(DATAFILE, "rb+");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    Account temp;
    int found = 0;
    while (fread(&temp, sizeof(Account), 1, fp)) {
        if (temp.accountNo == toAccNo) {
            found = 1;
            temp.balance += amt;
            fseek(fp, -sizeof(Account), SEEK_CUR);
            fwrite(&temp, sizeof(Account), 1, fp);
            break;
        }
    }
    fclose(fp);

    if (found) {
        acc->balance -= amt;
        updateAccount(acc);
        printf("Transfer successful! New Balance: %.2f\n", acc->balance);
    } else {
        printf("Target account not found.\n");
    }
}

int main() {
    int choice;
    while (1) {
        printf("\n===== Online Banking System =====\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            createAccount();
        } else if (choice == 2) {
            Account acc;
            if (login(&acc)) {
                int ch;
                do {
                    printf("\n--- Welcome %s ---\n", acc.name);
                    printf("1. Balance Inquiry\n");
                    printf("2. Deposit\n");
                    printf("3. Withdraw\n");
                    printf("4. Transfer\n");
                    printf("5. Logout\n");
                    printf("Enter choice: ");
                    scanf("%d", &ch);

                    switch (ch) {
                        case 1: balanceInquiry(&acc); break;
                        case 2: deposit(&acc); break;
                        case 3: withdraw(&acc); break;
                        case 4: transfer(&acc); break;
                        case 5: printf("Logging out...\n"); break;
                        default: printf("Invalid choice.\n");
                    }
                } while (ch != 5);
            }
        } else if (choice == 3) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }
    return 0;
}
