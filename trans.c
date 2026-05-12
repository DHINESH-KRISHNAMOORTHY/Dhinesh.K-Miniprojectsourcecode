#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_ACCOUNTS 100
#define DATA_FILE "credit.dat"
#define TEXT_FILE "accounts.txt"
#define MAX_LAST_NAME 15
#define MAX_FIRST_NAME 10

// Structure to represent client data
struct ClientData {
    unsigned int accountNumber;
    char lastName[MAX_LAST_NAME];
    char firstName[MAX_FIRST_NAME];
    double balance;
};

// Function prototypes
unsigned int getMenuChoice(void);
void createTextFile(FILE *readPtr);
void updateAccount(FILE *fPtr);
void addNewAccount(FILE *fPtr);
void deleteAccount(FILE *fPtr);
int validateAccountNumber(unsigned int accountNum);
void clearInputBuffer(void);
void initializeDataFile(FILE *fPtr);

int main(void) {
    FILE *dataFilePtr;
    unsigned int choice;

    // Welcome message
    printf("Welcome to the Client Account Management System\n");
    printf("===============================================\n");

    // Open or create the data file
    if ((dataFilePtr = fopen(DATA_FILE, "rb+")) == NULL) {
        // File does not exist, create it
        dataFilePtr = fopen(DATA_FILE, "wb+");
        if (dataFilePtr == NULL) {
            fprintf(stderr, "Error: Unable to create data file '%s'.\n", DATA_FILE);
            exit(EXIT_FAILURE);
        }
        // Initialize with blank records
        initializeDataFile(dataFilePtr);
        printf("Data file initialized with %d blank records.\n", MAX_ACCOUNTS);
    }

    // Main menu loop
    while ((choice = getMenuChoice()) != 5) {
        switch (choice) {
            case 1:
                createTextFile(dataFilePtr);
                break;
            case 2:
                updateAccount(dataFilePtr);
                break;
            case 3:
                addNewAccount(dataFilePtr);
                break;
            case 4:
                deleteAccount(dataFilePtr);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    // Close the file and exit
    fclose(dataFilePtr);
    printf("Thank you for using the Client Account Management System.\n");
    return EXIT_SUCCESS;
}

// Display menu and get user choice with validation
unsigned int getMenuChoice(void) {
    unsigned int choice;
    int validInput;

    do {
        printf("\nMenu Options:\n");
        printf("1 - Create text file from accounts\n");
        printf("2 - Update an account\n");
        printf("3 - Add a new account\n");
        printf("4 - Delete an account\n");
        printf("5 - Exit the program\n");
        printf("Enter your choice (1-5): ");

        validInput = scanf("%u", &choice);
        clearInputBuffer();

        if (validInput != 1 || choice < 1 || choice > 5) {
            printf("Invalid input. Please enter a number between 1 and 5.\n");
            validInput = 0;
        }
    } while (!validInput);

    return choice;
}

// Initialize the data file with blank records
void initializeDataFile(FILE *fPtr) {
    struct ClientData blankClient = {0, "", "", 0.0};

    for (size_t i = 0; i < MAX_ACCOUNTS; ++i) {
        if (fwrite(&blankClient, sizeof(struct ClientData), 1, fPtr) != 1) {
            fprintf(stderr, "Error: Failed to initialize record %zu.\n", i + 1);
            exit(EXIT_FAILURE);
        }
    }
}

// Create a formatted text file from the binary data
void createTextFile(FILE *readPtr) {
    FILE *writePtr;
    struct ClientData client;

    // Open the text file for writing
    if ((writePtr = fopen(TEXT_FILE, "w")) == NULL) {
        fprintf(stderr, "Error: Unable to open text file '%s' for writing.\n", TEXT_FILE);
        return;
    }

    // Rewind to the beginning of the data file
    rewind(readPtr);

    // Write header
    fprintf(writePtr, "%-6s%-16s%-11s%10s\n", "Acct", "Last Name", "First Name", "Balance");

    // Read and write each valid record
    while (fread(&client, sizeof(struct ClientData), 1, readPtr) == 1) {
        if (client.accountNumber != 0) {
            fprintf(writePtr, "%-6u%-16s%-11s%10.2f\n",
                    client.accountNumber, client.lastName, client.firstName, client.balance);
        }
    }

    // Close the text file
    fclose(writePtr);
    printf("Text file '%s' created successfully.\n", TEXT_FILE);
}

// Update an existing account's balance
void updateAccount(FILE *fPtr) {
    unsigned int accountNum;
    double transactionAmount;
    struct ClientData client;
    int validInput;

    // Get and validate account number
    do {
        printf("Enter account number to update (1-%d): ", MAX_ACCOUNTS);
        validInput = scanf("%u", &accountNum);
        clearInputBuffer();

        if (validInput != 1 || !validateAccountNumber(accountNum)) {
            printf("Invalid account number. Please enter a number between 1 and %d.\n", MAX_ACCOUNTS);
            validInput = 0;
        }
    } while (!validInput);

    // Seek to the record
    if (fseek(fPtr, (accountNum - 1) * sizeof(struct ClientData), SEEK_SET) != 0) {
        fprintf(stderr, "Error: Unable to seek to account %u.\n", accountNum);
        return;
    }

    // Read the record
    if (fread(&client, sizeof(struct ClientData), 1, fPtr) != 1) {
        fprintf(stderr, "Error: Unable to read account %u.\n", accountNum);
        return;
    }

    // Check if account exists
    if (client.accountNumber == 0) {
        printf("Account %u does not exist.\n", accountNum);
        return;
    }

    // Display current balance
    printf("Account %u - %s %s\n", client.accountNumber, client.firstName, client.lastName);
    printf("Current balance: $%.2f\n", client.balance);

    // Get transaction amount
    do {
        printf("Enter transaction amount (+ for deposit, - for withdrawal): $");
        validInput = scanf("%lf", &transactionAmount);
        clearInputBuffer();

        if (validInput != 1) {
            printf("Invalid amount. Please enter a valid number.\n");
            validInput = 0;
        }
    } while (!validInput);

    // Update balance
    client.balance += transactionAmount;

    // Seek back and write the updated record
    if (fseek(fPtr, -((long)sizeof(struct ClientData)), SEEK_CUR) != 0 ||
        fwrite(&client, sizeof(struct ClientData), 1, fPtr) != 1) {
        fprintf(stderr, "Error: Unable to update account %u.\n", accountNum);
        return;
    }

    printf("Account updated successfully. New balance: $%.2f\n", client.balance);
}

// Add a new account
void addNewAccount(FILE *fPtr) {
    struct ClientData client = {0, "", "", 0.0};
    unsigned int accountNum;
    int validInput;
    char inputBuffer[256];

    // Get and validate account number
    do {
        printf("Enter new account number (1-%d): ", MAX_ACCOUNTS);
        validInput = scanf("%u", &accountNum);
        clearInputBuffer();

        if (validInput != 1 || !validateAccountNumber(accountNum)) {
            printf("Invalid account number. Please enter a number between 1 and %d.\n", MAX_ACCOUNTS);
            validInput = 0;
        }
    } while (!validInput);

    // Seek to the record
    if (fseek(fPtr, (accountNum - 1) * sizeof(struct ClientData), SEEK_SET) != 0) {
        fprintf(stderr, "Error: Unable to seek to account %u.\n", accountNum);
        return;
    }

    // Read the record
    if (fread(&client, sizeof(struct ClientData), 1, fPtr) != 1) {
        fprintf(stderr, "Error: Unable to read account %u.\n", accountNum);
        return;
    }

    // Check if account already exists
    if (client.accountNumber != 0) {
        printf("Account %u already exists.\n", accountNum);
        return;
    }

    // Get client information
    printf("Enter client details:\n");

    // Last name
    printf("Last name (max %d characters): ", MAX_LAST_NAME - 1);
    if (fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        inputBuffer[strcspn(inputBuffer, "\n")] = '\0'; // Remove newline
        strncpy(client.lastName, inputBuffer, MAX_LAST_NAME - 1);
        client.lastName[MAX_LAST_NAME - 1] = '\0';
    }

    // First name
    printf("First name (max %d characters): ", MAX_FIRST_NAME - 1);
    if (fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        inputBuffer[strcspn(inputBuffer, "\n")] = '\0';
        strncpy(client.firstName, inputBuffer, MAX_FIRST_NAME - 1);
        client.firstName[MAX_FIRST_NAME - 1] = '\0';
    }

    // Balance
    do {
        printf("Initial balance: $");
        validInput = scanf("%lf", &client.balance);
        clearInputBuffer();

        if (validInput != 1) {
            printf("Invalid balance. Please enter a valid number.\n");
            validInput = 0;
        }
    } while (!validInput);

    // Set account number and write
    client.accountNumber = accountNum;

    if (fseek(fPtr, (accountNum - 1) * sizeof(struct ClientData), SEEK_SET) != 0 ||
        fwrite(&client, sizeof(struct ClientData), 1, fPtr) != 1) {
        fprintf(stderr, "Error: Unable to add account %u.\n", accountNum);
        return;
    }

    printf("Account %u added successfully.\n", accountNum);
}

// Delete an existing account
void deleteAccount(FILE *fPtr) {
    struct ClientData client;
    struct ClientData blankClient = {0, "", "", 0.0};
    unsigned int accountNum;
    int validInput;

    // Get and validate account number
    do {
        printf("Enter account number to delete (1-%d): ", MAX_ACCOUNTS);
        validInput = scanf("%u", &accountNum);
        clearInputBuffer();

        if (validInput != 1 || !validateAccountNumber(accountNum)) {
            printf("Invalid account number. Please enter a number between 1 and %d.\n", MAX_ACCOUNTS);
            validInput = 0;
        }
    } while (!validInput);

    // Seek to the record
    if (fseek(fPtr, (accountNum - 1) * sizeof(struct ClientData), SEEK_SET) != 0) {
        fprintf(stderr, "Error: Unable to seek to account %u.\n", accountNum);
        return;
    }

    // Read the record
    if (fread(&client, sizeof(struct ClientData), 1, fPtr) != 1) {
        fprintf(stderr, "Error: Unable to read account %u.\n", accountNum);
        return;
    }

    // Check if account exists
    if (client.accountNumber == 0) {
        printf("Account %u does not exist.\n", accountNum);
        return;
    }

    // Confirm deletion
    printf("Account %u - %s %s, Balance: $%.2f\n", client.accountNumber,
           client.firstName, client.lastName, client.balance);
    printf("Are you sure you want to delete this account? (y/n): ");
    char confirm;
    scanf(" %c", &confirm);
    clearInputBuffer();

    if (confirm != 'y' && confirm != 'Y') {
        printf("Deletion cancelled.\n");
        return;
    }

    // Write blank record
    if (fseek(fPtr, (accountNum - 1) * sizeof(struct ClientData), SEEK_SET) != 0 ||
        fwrite(&blankClient, sizeof(struct ClientData), 1, fPtr) != 1) {
        fprintf(stderr, "Error: Unable to delete account %u.\n", accountNum);
        return;
    }

    printf("Account %u deleted successfully.\n", accountNum);
}

// Validate account number
int validateAccountNumber(unsigned int accountNum) {
    return accountNum >= 1 && accountNum <= MAX_ACCOUNTS;
}

// Clear input buffer to handle invalid inputs
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}