// Areeba Shakeel Siddiqi
// FA24-BSE-085

// Alia Ahmad
// FA24-BSE-003

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TRANSACTIONS 100
#define MAX_ACCOUNTS 50

// ACCOUNT STRUCTURE
typedef struct {
    int accountId;
    char accountHolder[50];
    int pin;
    int balance;
    char accountType[20];
    char transactions[MAX_TRANSACTIONS][100];
    int transactionCount;
    int isActive; 
    
} Account;

// GLOBAL VARIABLES
Account accounts[MAX_ACCOUNTS];
int totalAccounts = 0;
int currentAccountIndex = -1; 

//prototypes
void clearInvalidInput();
int inputChecker(const char *message);
int findAccountById(int accountId);
int pinCheck(int accountId, int enter_pin);
void createAccount();
int loginAccount() ;
void saveTransaction(const char* msg);
void depositMoney();
void withdrawMoney();
void sendMoney();
void check_balance();
void viewAccountDetails();
void viewTransactions();
void main_menu();

// Clears prevoious input if letters was sent as an input
void clearInvalidInput() 
{
    int c;
    while ((c = getchar()) != '\n') { }
}

// checks if input is an integer
int inputChecker(const char *message) 
{
    int value;
    char ch;  
    while (1) 
    {
        printf("%s", message);

        // Check scanf return value
        if (scanf("%d", &value) == 1) {
            clearInvalidInput();  
            if (value > 0) {
                return value;    
            } else {
                printf("Invalid! Must be a positive number.\n");
            }
        } else {
            printf("Invalid input! Please enter a number.\n");
            clearInvalidInput(); 
        }
    }
}


// FIND ACCOUNT BY ID
int findAccountById(int accountId) {
    for (int i = 0; i < totalAccounts; i++) {
        if (accounts[i].accountId == accountId && accounts[i].isActive) {
            return i;
        }
    }
    return -1; 
}

// PIN CHECK
int pinCheck(int accountId, int enter_pin) {
    int accountIndex = findAccountById(accountId);
    
    if (accountIndex != -1 && accounts[accountIndex].pin == enter_pin && accounts[accountIndex].isActive) {
        currentAccountIndex = accountIndex; 
        return 1; 
    }
    return 0;
}

// CREATE ACCOUNT
void createAccount() {
    if (totalAccounts >= MAX_ACCOUNTS) {
        printf("Maximum number of accounts reached!\n");
        return;
    }

    Account newAccount;

    printf("\n--- Create New Account ---\n");
    printf("Enter Account Holder Name: ");
    scanf("%s", newAccount.accountHolder);
    clearInvalidInput(); 

    newAccount.accountId = 1000 + totalAccounts + 1;
   
    int x = 5;
    while(x !=-1){
    newAccount.pin = inputChecker("Set your 4-digit PIN: ");
    int count = 0;
    int temp = newAccount.pin;
    while( temp > 0 )
    {
       temp =  temp / 10;
        
        count ++;
        
    }
    if(count == 4)
    {
        break; 
    }
    else{
        x--;
        if (x == 0)
        {
            return;
        }
        
    }
    }
    printf("Select Account Type:\n1. Savings Account\n2. Current Account\n");
    int typeChoice = inputChecker("Enter choice (1-2): ");

    if (typeChoice == 1)
        strcpy(newAccount.accountType, "Savings");
    else if (typeChoice == 2)
        strcpy(newAccount.accountType, "Current");
    else {
        strcpy(newAccount.accountType, "Savings");
        printf("Invalid choice. Defaulting to Savings.\n");
    }

    int initialDeposit = inputChecker("Enter initial deposit amount: Rs. ");
    if (initialDeposit <= 0) {
        printf("Invalid amount. Account creation cancelled.\n");
        return;
    }

    newAccount.balance = initialDeposit;
    newAccount.transactionCount = 0;
    newAccount.isActive = 1;

    sprintf(newAccount.transactions[0], "Initial Deposit: Rs.%d", initialDeposit);
    newAccount.transactionCount = 1;

    accounts[totalAccounts] = newAccount;
    totalAccounts++;

    printf("\n Account created successfully!\n");
    printf("Your Account ID: %d\n", newAccount.accountId);
    printf("Account Type: %s\n", newAccount.accountType);
    printf("Initial Balance: Rs.%d\n", newAccount.balance);
}

// LOGIN
int loginAccount() 
{
    int pin; 
    int accountId = inputChecker("\n--- Login to Your Account ---\nEnter Account ID: ");
    int check = 0;
    for(int i =0 ; i < MAX_ACCOUNTS ; i++)
    {
        if((accounts+i)->accountId  == accountId)
        {   
            check = 1;
            break;
        }
    }
    if(check!=1)
    {
        printf("Account doesn't exist");
        return 0;
    }
    int x = 5;
    while(x !=-1)
    {
    pin = inputChecker("Enter your 4 digit PIN: ");
    int count = 0;
    int temp = pin;
    while( temp > 0 )
    {
       temp = temp / 10;
        count ++;
    }
    if(count < 5 && count > 0)
    {
        break; 
    }
    else{
        x--;
        if (x == 0)
        {
            return 0;
        }
        
    }
    }

    if (pinCheck(accountId, pin)) {
        printf(" Login successful! Welcome %s\n", accounts[currentAccountIndex].accountHolder);
        return 1;
    } else {
        printf(" Invalid Account ID or PIN. Access denied.\n");
        return 0;
    }
}

// SAVE TRANSACTION
void saveTransaction(const char* msg) {
    if (accounts[currentAccountIndex].transactionCount < MAX_TRANSACTIONS) {
        strcpy(accounts[currentAccountIndex].transactions[accounts[currentAccountIndex].transactionCount], msg);
        accounts[currentAccountIndex].transactionCount++;
    } else {
        printf(" Transaction history full!\n");
    }
}

// DEPOSIT MONEY
void depositMoney() {
    int amount = inputChecker("\n--- Deposit Money ---\nEnter amount: Rs. ");
    if (amount <= 0) { 
        printf("Invalid amount!\n"); 
        return; 
    }

    accounts[currentAccountIndex].balance += amount;

    char msg[100];
    sprintf(msg, "Deposited Rs.%d", amount);
    saveTransaction(msg);

    printf("Rs.%d deposited!\n", amount);
}

// WITHDRAW MONEY
void withdrawMoney() {
    printf("\n--- Withdraw Money ---\nCurrent Balance: Rs.%d\n", accounts[currentAccountIndex].balance);

    int amount = inputChecker("Enter amount: Rs. ");
    if (amount <= 0) { 
        printf("Invalid!\n"); 
        return; 
    }
    if (amount > accounts[currentAccountIndex].balance) { 
        printf("Insufficient!\n"); 
        return; 
    }

    accounts[currentAccountIndex].balance -= amount;
    char msg[100];
    sprintf(msg, "Withdrew Rs.%d", amount);
    saveTransaction(msg);

    printf("Rs.%d withdrawn!\n", amount);
}

// SEND MONEY (malloc for recipient name)
void sendMoney() {
    printf("\n--- Send Money ---\nCurrent Balance: Rs.%d\n", accounts[currentAccountIndex].balance);

    char *name = (char*) malloc(50 * sizeof(char));
    if (!name) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter recipient name: ");
    scanf("%s", name);
    
    clearInvalidInput(); // remove leftover newline

    int amount = inputChecker("Enter amount: Rs. ");
    if (amount <= 0) { 
        printf("Invalid!\n"); 
        free(name); 
        return; 
    }
    if (amount > accounts[currentAccountIndex].balance) { 
        printf("Insufficient!\n"); 
        free(name); 
        return; 
    }

    accounts[currentAccountIndex].balance -= amount;

    char msg[100];
    sprintf(msg, "Sent Rs.%d to %s", amount, name);
    saveTransaction(msg);

    printf(" Money sent to %s!\n", name);

    free(name);
}

// CHECK BALANCE
void check_balance() {
    printf("\n--- Account Balance ---\n");
    printf("Account Holder: %s\n", accounts[currentAccountIndex].accountHolder);
    printf("Current Balance: Rs.%d\n", accounts[currentAccountIndex].balance);
    printf("Account Type: %s\n", accounts[currentAccountIndex].accountType);
}

// VIEW ACCOUNT DETAILS
void viewAccountDetails() {
    printf("\n--- Account Details ---\n");
    printf("Account ID: %d\n", accounts[currentAccountIndex].accountId);
    printf("Account Holder: %s\n", accounts[currentAccountIndex].accountHolder);
    printf("Account Type: %s\n", accounts[currentAccountIndex].accountType);
    printf("Current Balance: Rs.%d\n", accounts[currentAccountIndex].balance);
    printf("Total Transactions: %d\n", accounts[currentAccountIndex].transactionCount);
}

// VIEW TRANSACTIONS
void viewTransactions() {
    printf("\n--- Transaction History ---\n");
    if (accounts[currentAccountIndex].transactionCount == 0) {
        printf("No transactions yet.\n");
        return;
    }
    for (int i = 0; i < accounts[currentAccountIndex].transactionCount; i++) {
        printf("%d. %s\n", i+1, accounts[currentAccountIndex].transactions[i]);
    }
}

// MAIN MENU
void main_menu() {
    int choice;
    do {
        printf("\n--- Main Menu ---\n");
        printf("1. Deposit Money\n2. Withdraw Money\n3. Send Money\n4. Check Balance\n5. View Account Details\n6. View Transaction History\n7. Logout\n");

        choice = inputChecker("Enter your choice: ");

        switch (choice) {
            case 1: 
            {
                depositMoney(); 
                break;
            }
            case 2: 
            {
                withdrawMoney();
                 break;
            }
            case 3: 
            {
                sendMoney();
                 break;
            }
            case 4:
            {
                check_balance();
                break;
            }
            case 5: 
            {
                viewAccountDetails(); 
                break;
            }
            case 6:
            {
                viewTransactions();
                break;
            }
            case 7:
            {
                printf("Logging out...\n");
                currentAccountIndex = -1;
                break;
            }
            default:
                printf("Invalid choice!\n");
        }
    } while (choice <7);
}

// MAIN BODY
int main() {
    int mainChoice;

    printf("\n\t\"WELCOME TO QUICK PAY\"\n");

    do {
        printf("\n--- Quick Pay Banking System ---\n");
        printf("1. Create New Account\n2. Login to Existing Account\n3. Exit\n");

        mainChoice = inputChecker("Enter your choice (1-3): ");
        //checks for valid main choice
        while(1){
            if (mainChoice > 0 && mainChoice < 4 )
            {
                break;
            }
            else{
                printf("\nIvalid Choice Number must be between 1 & 3!\n");
                mainChoice = inputChecker("Enter your choice (1-3): "); 
            }
        }
        
        switch (mainChoice) {
            case 1:
            {
                createAccount();
                break;}
            case 2:{
                if (loginAccount()) {
                    main_menu(); 
                }
                break;
            }
            case 3:
            {
                printf(" \n\nThank you for using Quick Pay!\n");
                break;
            }
            
        }
    } while (mainChoice < 3);

    return 0;
}

