# Client Account Management System

## Project Overview

The Client Account Management System is a banking management application built in C. It uses binary file handling and random-access file operations to store and manage customer account information permanently.

The system allows users to:
- Add new accounts
- Update account balances
- Delete accounts
- Generate account reports
- Store records permanently in files

The main data file used by the project is `credit.dat`.

## Features

- Menu-driven banking interface
- Random-access file management
- Add new customer accounts
- Update account balances
- Delete existing accounts
- Generate text report files
- Input validation
- Permanent data storage
- Error handling for file operations
- Structured account management

## Concepts Used

- Structures in C
- File handling
- Random-access files
- Functions and modular programming
- Loops and iteration
- Conditional statements
- Arrays and strings
- Input validation
- Macros using `#define`
- Standard C libraries

## File Handling Functions Used

- `fopen()` – Opens or creates files
- `fclose()` – Closes files
- `fwrite()` – Writes binary records
- `fread()` – Reads binary records
- `fprintf()` – Writes formatted text
- `fseek()` – Moves the file pointer
- `rewind()` – Resets the file pointer
- `scanf()` – Reads user input
- `fgets()` – Reads string input

## Algorithm

### 1. Program Initialization

1. Start the program
2. Display the welcome message
3. Open `credit.dat`
4. If `credit.dat` does not exist:
   - Create the file
   - Initialize blank records

### 2. Display Menu

- Create text file
- Update account
- Add account
- Delete account
- Exit program

### 3. Add New Account

1. Enter account number
2. Validate account number
3. Check whether account exists
4. Enter customer details
5. Store record in file
6. Display success message

### 4. Update Existing Account

1. Enter account number
2. Read account details
3. Display current balance
4. Enter transaction amount
5. Update balance
6. Save updated record
7. Display updated balance

### 5. Delete Account

1. Enter account number
2. Verify account existence
3. Ask for confirmation
4. Replace account details with a blank record
5. Display deletion message

### 6. Create Text File

1. Open the text file
2. Read all account records
3. Write formatted data to the text file
4. Close the text file
5. Display success message

### 7. Program Termination

- Close any open files
- Display exit message

## Example Input and Output

### Sample session

```text
Welcome to the Client Account Management System
===============================================

Menu Options:
1 - Create text file from accounts
2 - Update an account
3 - Add a new account
4 - Delete an account
5 - Exit the program
Enter your choice (1-5): 3

Enter new account number (1-100): 10
Enter client details:
Last name (max 14 characters): Smith
First name (max 9 characters): Jane
Initial balance: $1500.00
Account 10 added successfully.

Menu Options:
1 - Create text file from accounts
2 - Update an account
3 - Add a new account
4 - Delete an account
5 - Exit the program
Enter your choice (1-5): 2

Enter account number to update (1-100): 10
Account 10 - Jane Smith
Current balance: $1500.00
Enter transaction amount (+ for deposit, - for withdrawal): $250.00
Account updated successfully. New balance: $1750.00

Menu Options:
1 - Create text file from accounts
2 - Update an account
3 - Add a new account
4 - Delete an account
5 - Exit the program
Enter your choice (1-5): 1
Text file 'accounts.txt' created successfully.

Menu Options:
1 - Create text file from accounts
2 - Update an account
3 - Add a new account
4 - Delete an account
5 - Exit the program
Enter your choice (1-5): 5
Thank you for using the Client Account Management System.
```

### Generated report example (`accounts.txt`)

```text
Acct  Last Name      First Name  Balance
10    Smith          Jane        1750.00
```

