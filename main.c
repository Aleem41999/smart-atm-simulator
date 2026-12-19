#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define MAX_USERS     50
#define ACCOUNTS_FILE "atm_accounts.txt"   // all registered users + balances
#define HISTORY_FILE  "atm_history.txt"    // every transaction ever made

/* ====================================================================
   WEEK 13 CONCEPT: STRUCTURE DEFINITION (PF_Lecture_13)
   Groups student name, ID, PIN, and balance under a single structure.
   ==================================================================== */
struct UserAccount {
    char name[50];
    int id;
    int pin;
    float balance;
};

// Function Prototypes (Week 10 - PF_Lecture_10)
void saveToFile(struct UserAccount users[], int count);
int loadFromFile(struct UserAccount users[]);
void showAllRecords(struct UserAccount users[], int count);
void registerAccounts(struct UserAccount users[], int *count);
int findByID(struct UserAccount users[], int count, int id);
int loginUser(struct UserAccount users[], int count, int loginID, int loginPin);
void checkBalance(struct UserAccount user);
void depositMoney(struct UserAccount *user);
void withdrawMoney(struct UserAccount *user);
void logTransaction(struct UserAccount user, char type[], float amount);
void showHistory(int id);
int readInt(int *out);
void askInt(int *out);
void askFloat(float *out);

int main() {
    struct UserAccount users[MAX_USERS];
    int userCount = 0;
    int choice;

    // Load ALL previous records from file every time the program starts (Week 14 & 15)
    userCount = loadFromFile(users);
    printf("===========================================\n");
    printf("   Previous records loaded from file: %d\n", userCount);
    printf("===========================================\n");
    showAllRecords(users, userCount);

/* ====================================================================
   PART 1: MAIN MENU & REGISTRATION CONTROLLER
   WRITTEN BY: Asbah Akber (Student ID: 20261-41047) - Group Lead
   ==================================================================== */
    do {
        printf("\n===========================================\n");
        printf("     SMART ATM - FILE & STRUCT SYSTEM      \n");
        printf("===========================================\n");
        printf("Registered Accounts in File: %d\n", userCount);
        printf("1. Register New Account(s)\n");
        printf("2. Login to Account\n");
        printf("3. View All Saved Records\n");
        printf("4. Exit System\n");
        printf("Select an option (1-4): ");
        if (!readInt(&choice)) choice = 0;

        if (choice == 1) {
            registerAccounts(users, &userCount);
            saveToFile(users, userCount); // Save to disk after registration
        } else if (choice == 2) {
            if (userCount == 0) {
                printf("\nNo accounts registered! Please register an account first.\n");
                continue;
            }

            int loginID, loginPin;
            printf("\n--- ATM LOGIN ---\n");
            printf("Enter Student ID: ");
            if (!readInt(&loginID)) loginID = -1;
            printf("Enter 4-Digit PIN: ");
            if (!readInt(&loginPin)) loginPin = -1;

            int userIndex = loginUser(users, userCount, loginID, loginPin);

            if (userIndex == -1) {
                printf("\nLogin Failed! Incorrect Student ID or PIN.\n");
            } else {
                printf("\nLogin Successful! Welcome, %s (ID: %d)\n", users[userIndex].name, users[userIndex].id);

/* ====================================================================
   PART 2: USER SESSION & BALANCE MODULE
   WRITTEN BY: Syed Abdul Aleem (Student ID: 20261-40812)
   ==================================================================== */
                int userChoice;
                do {
                    printf("\n-------------------------------------------\n");
                    printf("             ACCOUNT MENU (%s)             \n", users[userIndex].name);
                    printf("-------------------------------------------\n");
                    printf("1. Check Account Balance\n");
                    printf("2. Deposit Money\n");
                    printf("3. Withdraw Money\n");
                    printf("4. Transaction History\n");
                    printf("5. Logout\n");
                    printf("Select an option (1-5): ");
                    if (!readInt(&userChoice)) userChoice = 0;

                    switch (userChoice) {
                        case 1:
                            checkBalance(users[userIndex]);
                            break;

/* ====================================================================
   PART 3: DEPOSIT, WITHDRAWAL & POINTER TRANSACTIONS
   WRITTEN BY: Armaghan Khan (Student ID: 20261-41999)
   ==================================================================== */
                        case 2:
                            depositMoney(&users[userIndex]); // Pass by reference (Pointers)
                            saveToFile(users, userCount);     // Persist changes to file
                            break;

                        case 3:
                            withdrawMoney(&users[userIndex]); // Pass by reference (Pointers)
                            saveToFile(users, userCount);    // Persist changes to file
                            break;

                        case 4:
                            showHistory(users[userIndex].id);
                            break;

                        case 5:
                            printf("\nLogging out user %s...\n", users[userIndex].name);
                            break;

                        default:
                            printf("\nInvalid option! Try again.\n");
                    }
                } while (userChoice != 5);
            }
        } else if (choice == 3) {
            showAllRecords(users, userCount);
        } else if (choice == 4) {
            saveToFile(users, userCount);
            printf("\nAll records saved to %s. Goodbye!\n", ACCOUNTS_FILE);
        } else {
            printf("\nInvalid choice! Please select 1 to 4.\n");
        }
    } while (choice != 4);

    return 0;
}

/* ====================================================================
   PART 4: FILE HANDLING & HELPER FUNCTIONS
   WRITTEN BY: Syed Sajjad Jafry (Student ID: 20261-41025)
   ==================================================================== */

// Week 14 & 15: Writes structure array data to disk file (PF_Lecture_14)
void saveToFile(struct UserAccount users[], int count) {
    int i;
    FILE *fp = fopen(ACCOUNTS_FILE, "w");
    if (fp == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%s %d %d %.2f\n", users[i].name, users[i].id, users[i].pin, users[i].balance);
    }

    fclose(fp);
}

// Week 14 & 15: Reads structure array data from disk file (PF_Lecture_14)
int loadFromFile(struct UserAccount users[]) {
    FILE *fp = fopen(ACCOUNTS_FILE, "r");
    if (fp == NULL) {
        return 0; // File does not exist yet (first run)
    }

    int count = 0;
    while (count < MAX_USERS &&
           fscanf(fp, "%49s %d %d %f", users[count].name, &users[count].id,
                  &users[count].pin, &users[count].balance) == 4) {
        count++;
    }

    fclose(fp);
    return count;
}

// Displays every saved user record in a table (PIN is hidden)
void showAllRecords(struct UserAccount users[], int count) {
    int i;
    if (count == 0) {
        printf("No saved records yet.\n");
        return;
    }
    printf("\n%-4s %-15s %-10s %s\n", "No.", "Name", "ID", "Balance (Rs.)");
    printf("-------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-4d %-15s %-10d %.2f\n", i + 1, users[i].name, users[i].id, users[i].balance);
    }
    printf("-------------------------------------------\n");
}

// Week 10: Registration Function using Pointers for count
void registerAccounts(struct UserAccount users[], int *count) {
    int numToAdd, i;
    printf("\nHow many accounts to register (Available slots: %d)? ", MAX_USERS - *count);
    if (!readInt(&numToAdd)) numToAdd = 0;

    if (numToAdd <= 0 || (*count + numToAdd) > MAX_USERS) {
        printf("Invalid number of slots!\n");
        return;
    }

    for (i = 0; i < numToAdd; i++) {
        int idx = *count;
        printf("\n--- Registering Account #%d ---\n", idx + 1);
        printf("Enter Name (Single word): ");
        scanf("%49s", users[idx].name);

        printf("Enter Student ID: ");
        askInt(&users[idx].id);
        while (findByID(users, *count, users[idx].id) != -1) {
            printf("This ID is already registered! Enter another Student ID: ");
            askInt(&users[idx].id);
        }

        printf("Set 4-Digit PIN: ");
        askInt(&users[idx].pin);
        while (users[idx].pin < 1000 || users[idx].pin > 9999) {
            printf("PIN must be 4 digits (1000-9999). Set PIN again: ");
            askInt(&users[idx].pin);
        }

        printf("Enter Initial Deposit: Rs. ");
        askFloat(&users[idx].balance);
        if (users[idx].balance < 0) users[idx].balance = 0.0;

        (*count)++; // Increment count pointer
        logTransaction(users[idx], "OPENED", users[idx].balance);
        printf("Account for %s saved!\n", users[idx].name);
    }
}

// Returns index of the account with this ID, or -1
int findByID(struct UserAccount users[], int count, int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (users[i].id == id) return i;
    }
    return -1;
}

// Week 10: User Login Search Function
int loginUser(struct UserAccount users[], int count, int loginID, int loginPin) {
    int i;
    for (i = 0; i < count; i++) {
        if (users[i].id == loginID && users[i].pin == loginPin) {
            return i; // Return matching array index
        }
    }
    return -1; // Not found
}

// Week 10: Check Balance (Pass by Value)
void checkBalance(struct UserAccount user) {
    printf("\n[ACCOUNT BALANCE]\n");
    printf("Account Holder : %s\n", user.name);
    printf("Student ID     : %d\n", user.id);
    printf("Current Balance: Rs. %.2f\n", user.balance);
}

// Week 11 & 12: Deposit Money (Pass by Reference / Pointer)
void depositMoney(struct UserAccount *user) {
    float deposit;
    printf("\n[DEPOSIT MONEY]\n");
    printf("Enter amount to deposit: Rs. ");
    askFloat(&deposit);

    if (deposit <= 0) {
        printf("Invalid deposit amount!\n");
    } else {
        user->balance += deposit; // Arrow operator to update balance
        logTransaction(*user, "DEPOSIT", deposit);
        printf("Successfully deposited Rs. %.2f\n", deposit);
        printf("Updated Balance: Rs. %.2f\n", user->balance);
    }
}

// Week 11 & 12: Withdraw Money (Pass by Reference / Pointer)
void withdrawMoney(struct UserAccount *user) {
    float withdraw;
    printf("\n[WITHDRAW MONEY]\n");
    printf("Enter amount to withdraw: Rs. ");
    askFloat(&withdraw);

    if (withdraw <= 0) {
        printf("Invalid withdrawal amount!\n");
    } else if (withdraw > user->balance) {
        printf("Insufficient balance! Current balance: Rs. %.2f\n", user->balance);
    } else {
        user->balance -= withdraw; // Arrow operator to update balance
        logTransaction(*user, "WITHDRAW", withdraw);
        printf("Successfully withdrawn Rs. %.2f\n", withdraw);
        printf("Remaining Balance: Rs. %.2f\n", user->balance);
    }
}

// Week 14 & 15: Appends one transaction to the history file ("a" mode keeps old records)
void logTransaction(struct UserAccount user, char type[], float amount) {
    FILE *fp = fopen(HISTORY_FILE, "a");
    if (fp == NULL) return;

    char when[20];
    time_t now = time(NULL);
    strftime(when, sizeof(when), "%d-%m-%Y %H:%M", localtime(&now));

    // format: ID date time TYPE amount balance-after
    fprintf(fp, "%d %s %s %.2f %.2f\n", user.id, when, type, amount, user.balance);
    fclose(fp);
}

// Week 14 & 15: Reads the history file and shows only this user's transactions
void showHistory(int id) {
    FILE *fp = fopen(HISTORY_FILE, "r");
    if (fp == NULL) {
        printf("\nNo transaction history yet.\n");
        return;
    }

    int recID, found = 0;
    char date[12], timeStr[6], type[10];
    float amount, balance;

    printf("\n[TRANSACTION HISTORY]\n");
    printf("%-17s %-9s %-12s %s\n", "Date & Time", "Type", "Amount", "Balance");
    printf("-------------------------------------------------\n");
    while (fscanf(fp, "%d %11s %5s %9s %f %f", &recID, date, timeStr, type, &amount, &balance) == 6) {
        if (recID == id) {
            printf("%s %-5s %-9s %-12.2f %.2f\n", date, timeStr, type, amount, balance);
            found++;
        }
    }
    if (found == 0) printf("No transactions found for this account.\n");
    printf("-------------------------------------------------\n");

    fclose(fp);
}

// Safe input helpers: a letter typed where a number is expected can no longer
// make a prompt repeat forever, because the bad text is thrown away every time.
static void clearLine(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Reads one integer. Returns 1 on success, 0 if the input was not a number.
int readInt(int *out) {
    int ok = scanf("%d", out);
    if (ok == EOF) {              // input closed: stop instead of looping
        printf("\nInput ended. Exiting.\n");
        exit(0);
    }
    clearLine();
    return ok == 1;
}

// Keeps asking until the user types a valid whole number.
void askInt(int *out) {
    while (!readInt(out)) {
        printf("Please type a number: ");
    }
}

// Keeps asking until the user types a valid amount.
void askFloat(float *out) {
    int ok;
    while ((ok = scanf("%f", out)) != 1) {
        if (ok == EOF) {
            printf("\nInput ended. Exiting.\n");
            exit(0);
        }
        clearLine();
        printf("Please type a number: ");
    }
    clearLine();
}
