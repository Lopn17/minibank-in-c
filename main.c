#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ACCOUNTS 100
#define MAX_HISTORY 300
#define MAX_LEN 50

typedef struct{
    char accountId[10];
    char name[30];
    char pin[12];
    char role[30];
    float balance;
    bool isBlocked;
    char history[MAX_HISTORY][MAX_LEN];
    int countHistory;
} Account;

// GENERAL FUNCTION
void alertFunc(int alertID, float balanceDiff);
void clearScreen(void);
void clearInputBuffer(void);
int getIntInput(const char *prompt);
float getFloatInput(const char *prompt);
void pauseScreen();
int loginUser(Account account[], int countAccounts, bool rememberMe);
bool verifyPin(const Account *user);
bool isAdmin(Account *user);
bool isUser(Account *user);

// DISPLAY MENU
void displayMenu(Account *user);
void userMenu(Account *user);
void adminMenu(Account *user);

// USER MENU
void addHistory(Account *user, const char *action, float amount);
void handleDeposit(Account *user, int *alert);
void handleWithdraw(Account *user, int *alert);
void transactionHistory(const Account *user);
bool isAccountIdValid(int index, char recipientID[], Account *user, Account accounts[], int countAccounts);
int searchAccount(Account *user, Account accounts[], int countAccounts);
void handleTransfer(Account *user, Account accounts[], int countAccounts, int *alert); // add alert later

// ADMIN MENU
void viewAllAccounts(Account *user);

int main() {

    float oldBalance = 0.0f;
    float balanceDiff = 0.0f;
    int choice = 0;
    bool invalidChoice = false;
    int alert = 0;
    bool programOver = false;
    bool rememberMe = false;
    int countAccounts = 0;
    
    //  Omit MAX_ACCOUNTS (Only if you never add new accounts at runtime)
    // so that we can use: int countAccounts = sizeof(accounts) / sizeof(accounts[0]); // Evaluates to 4
    // not yet lol

    Account accounts[MAX_ACCOUNTS] = {
        {
            .accountId = "1001",
            .name = "nagatsu",
            .pin = "123456",
            .role = "user",
            .balance = 1000.0f,
            .isBlocked = false
        },
        {
            .accountId = "1002",
            .name = "bobby",
            .pin = "111000",
            .role = "user",
            .balance = 500.0f,
            .isBlocked = false
        },
        {
            .accountId = "1003",
            .name = "donny",
            .pin = "222333",
            .role = "user",
            .balance = 700.0f,
            .isBlocked = true
        },
        {
            .accountId = "9001",
            .name = "admin",
            .pin = "654321",
            .role = "admin",
            .balance = 0.0f,
            .isBlocked = false
        }
    };

    // account counter
    while (countAccounts < MAX_ACCOUNTS && accounts[countAccounts].accountId[0] != '\0') // accountId[0] checks the very first character of the accountId string
    {
        countAccounts++; //count the amount of accounts
    }

    // login logic
    int currentAccountIndex = loginUser(accounts, countAccounts, rememberMe);

    Account *user = &accounts[currentAccountIndex]; // which user account logged in, 
    
    while (true){ // while true start
        clearScreen();
        displayMenu(user);
        
        // invalid choice
        if (invalidChoice){
            printf("Invalid choice!\n");
            invalidChoice = false;
        }
        
        // alert
        if (alert != 0)
        {
            alertFunc(alert, balanceDiff);
            alert = 0;
        }

        // program over
        if (programOver){
            printf("Thank you %s! Good Bye.", user->name);
            break;
        }

        choice = getIntInput("Enter your choice: ");
        
        if (isUser(user)){ // user switch menu start
            switch (choice) {
                
                // pointer alert (&alert), change the alert value without function return.

                case 0: // Logout     
                    programOver = true;
                    break;
                
                case 1: // deposit
                    oldBalance = user->balance;
                    handleDeposit(user, &alert);
                    balanceDiff = user->balance - oldBalance;
                    if (alert == 0){alert = 1;} // alert
                    break;
                    
                case 2: // Withdraw
                    oldBalance = user->balance;
                    handleWithdraw(user, &alert);
                    balanceDiff = oldBalance - user->balance;
                    if (alert == 0){alert = 2;} // alert
                    break;
                    
                    case 3: // Transfer
                    oldBalance = user->balance;
                    handleTransfer(user, accounts, countAccounts, &alert);
                    balanceDiff = oldBalance - user->balance;
                    if (alert == 0){alert = 5;}
                    break;
                
                case 4: // transaction history
                    transactionHistory(user);
                    break;

                default:
                    invalidChoice = true;
                    break;
            }
        } // user switch menu end

        if (isAdmin(user)){
            switch (choice){
            case 0:
                programOver = true;
            break;

            case 1:
            printf("View All Accounts...\n");
            pauseScreen();
            break;
            
            case 2:
            printf("Block Account...\n");
            pauseScreen();
            break;
            
            case 3:
            printf("Unblock Account...\n");
            pauseScreen();
            break;
   
            default:
                invalidChoice = true;
            break;
            }
        }
    } // while true end
    return 0;
}

/* GENERAL FUNCTION */

void alertFunc(int alertID, float balanceDiff) {
    // alert
    if (alertID == 1){ // alert 1 = deposit successful alert
        printf("*Successfully Deposit $%.2f!\n",balanceDiff);
    } else if (alertID == 2){
        printf("*Successfully Withdraw $%.2f!\n",balanceDiff);
    } else if (alertID == 3){ // Wrong pin
        printf("*Wrong PIN! Transaction cancelled.\n");
    } else if (alertID == 4){ // General Canceled transaction
        printf("*Transaction cancelled!\n");
    } else if (alertID == 5){
        printf("*Successfully Transfered $%.2f!\n",balanceDiff);
    }
    
}

void clearScreen(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

void clearInputBuffer(void) {
    int c; while ((c = getchar()) != '\n' && c != EOF);
    // Clear leftover '\n' from scanf  
    // Clear invalid text ("STRING ETC")
}

int getIntInput(const char *prompt) 
{ // const char *prompt is a parameter that accepts a read-only text message (a string) to display to the user before reading their input.
    int value;
    while (true){
        printf("%s", prompt); // Prints whatever message you passed in
        if (scanf("%d", &value) == 1){
            clearInputBuffer(); // Removes trailing '\n' (or extra chars like "12abc")
            return value;
        }
        clearInputBuffer(); // Clears invalid text so scanf doesn't loop forever
        printf("*Invalid input! Please enter a valid whole number.\n");
    }
}

float getFloatInput(const char *prompt){
    float value;
    while (true){
        printf("%s", prompt); // Prints whatever message you passed in
        if (scanf("%f", &value) == 1){
            clearInputBuffer(); // Removes trailing '\n' (or extra chars like "12abc")
            return value;
        }
        clearInputBuffer(); // Clears invalid text so scanf doesn't loop forever
        printf("*Invalid input! Please enter a valid whole number.\n");
    }   
}

void pauseScreen() {
    getchar(); // wait for user to press enter
}

int loginUser(Account accounts[], int countAccounts, bool rememberMe) {
    bool hasError = false;
    bool isAccountBlocked = false;
    bool isLogin = false;

    char accId[30] = "";
    char accPin [30] = "";

    do{
        // remember me
        if (rememberMe){
            return 0; // immediately logged in to account with index 0
        }
        
        clearScreen();
        printf("Hello Welcome\n");

        // error check
        if (hasError){
            printf("*Invalid ID or PIN! Please try again.\n");
            hasError = false;
        }

        if (isAccountBlocked){
            printf("*Account is blocked! Please contact an admin.\n");
            isAccountBlocked = false;
        }
        
        printf("Account ID: ");
        fgets(accId, sizeof(accId), stdin);
        accId[strcspn(accId, "\n")] = '\0'; 
    
        printf("PIN: ");
        fgets(accPin, sizeof(accPin), stdin);
        accPin[strcspn(accPin, "\n")] = '\0';
        
        // Search through all accounts
        for (int i = 0; i < countAccounts; i++){
            if (strcmp(accId, accounts[i].accountId) == 0 && strcmp(accPin, accounts[i].pin) == 0){

                // check if the account is blocked
                if (accounts[i].isBlocked){
                    isAccountBlocked = true;
                    break;
                }

                isLogin = true;
                return i; // Save which user logged in
            }
        }
        
        if (!isLogin && !isAccountBlocked){
            hasError = true;
        }

    } while (!isLogin);   
}

bool verifyPin(const Account *user){
    char accPin[30] = "";

    printf("Enter your PIN to confirm: ");
    fgets(accPin, sizeof(accPin), stdin);
    accPin[strcspn(accPin, "\n")] = '\0';
    
    // compare pin
    // if true then return True
    if (strcmp(accPin, user->pin) == 0) { return true;} 
    
    // if false then return false and print wrong pin
    return false;
}

bool isAdmin(Account *user) {
    if (strcmp("admin", user->role) == 0){
        return true;
    } else {
        return false;
    }
}

bool isUser(Account *user) {
    if (strcmp("user", user->role) == 0){
        return true;
    } else {
        return false;
    }
}
/* GENERAL FUNCTION END */

/* DISPLAY MENU*/
void displayMenu(Account *user) {
    isAdmin(user) ? adminMenu(user) : userMenu(user);  
}

void userMenu(Account *user) {
    printf("*** Welcome to Minibank, %s! ***\n", user->name);
    printf("Balance: $%.2f\n", user->balance);
    printf("1. Deposit\n");
    printf("2. Withdraw\n");
    printf("3. Transfer [Unavailable]\n");
    printf("4. View History\n");
    printf("5. Change PIN [Unavailable]\n");
    printf("0. Logout\n");
}

void adminMenu(Account *user) {
    printf("### Minibank Admin Panel, Hello %s! ###\n", user->name);
    printf("1. View All Accounts\n");
    printf("2. Block Account\n");
    printf("3. Unblock Account\n");
    printf("0. Logout\n");
}

/* DISPLAY MENU END */

/* USER MENU */
void addHistory(Account *account, const char *action, float amount) {
    if (account->countHistory < MAX_HISTORY) {
        // append into the transaction history array
        snprintf(account->history[account->countHistory], MAX_LEN, action, amount);
        account->countHistory++;
    }
}

void handleDeposit(Account *user, int *alert) {
    if (!verifyPin(user)) {
        printf("*Wrong PIN! Transaction cancelled.\n");
        pauseScreen();
        *alert = 3;
        return;
    }

    printf("*Enter '-1' to cancel the transaction.\n");
    while (true){
        float amount = getFloatInput("Enter deposit amount: $");
        if (amount < 0){
            printf("*Transaction cancelled.");
            pauseScreen();
            *alert = 4;
            return;
        }
        
        if (amount == 0){  // amount must be more than zero
            printf("*Deposit amount should be more than $0\n");
            continue;    // Now jumps back to the outer 'while (true)' and asks again
        }
        
        user->balance += amount;
        addHistory(user, "Deposited $%.2f", amount);
        printf("*Successfully Deposited $%.2f!\n", amount); // alert replacement
        pauseScreen();
        return;
    }
}

void handleWithdraw(Account *user, int *alert) {
    if (!verifyPin(user)){
        printf("*Wrong PIN! Transaction cancelled.\n");
        pauseScreen();
        *alert = 3;
        return;
    }
    printf("*Enter '-1' to cancel the transaction.\n");
    while (true){
        float amount = getFloatInput("Enter withdraw amount: $");
        if (amount < 0){ // if user want to quit
            printf("*Transaction cancelled.");
            pauseScreen();
            *alert = 4;
            return;
        }

        if (amount > user->balance){ // balance must be sufficient
            printf("*Insufficient balance!\n");
            continue;
        }

        if (amount == 0){ // amount must be more than zero
            printf("*Withdraw amount should be more than $0\n");
            continue;
        }
        user->balance -= amount;
        addHistory(user, "Withdrawn $%.2f", amount);
        printf("Successfully Withdrawn $%.2f!\n", amount);
        pauseScreen();
        return; 
    }
}

void transactionHistory(const Account *user) {
    clearScreen();
    printf("=== Transaction History ===\n");
    if (user->countHistory == 0){
        printf("No transactions yet.\n");
    } else{
        for (int i = 0; i < user->countHistory; i++){
            printf("%d. %s\n", i+1, user->history[i]);
        }
    }
    printf("\nPress Enter to return to menu...");
    pauseScreen(); // Wait for user to press Enter
}

bool isAccountIdValid(int index, char recipientID[], Account *user, Account accounts[], int countAccounts) {
    if (strcmp(recipientID, accounts[index].accountId) == 0 && // check if the id exists in accounts array
        strcmp("admin", accounts[index].role) != 0 &&          // check if recipient role is admin
        !accounts[index].isBlocked)                            // check if the account is blocked
    {
        return true;
    } else {
        return false;
    }
}

int searchAccount(Account *user, Account accounts[], int countAccounts){ // gonna return index,
    char recipientID[30] = "";
    
    printf("Enter recipient ID: ");
    fgets(recipientID, sizeof(recipientID), stdin);
    recipientID[strcspn(recipientID, "\n")] = '\0';

    // search through all accounts
    for (int i = 0; i < countAccounts; i++){
        // If id is valid
        if (isAccountIdValid(i, recipientID, user, accounts, countAccounts)){
            // check if it's user's own id
            if (strcmp(user->accountId, accounts[i].accountId) == 0) {
                printf("Can't transfer to your own account!");
                pauseScreen();
                return -1; // -1 means not found
            }
            return i;
        }
    }

    printf("Recipient's ID cant be found");
    pauseScreen();
    return -1; // -1 means not found
}

void handleTransfer(Account *user, Account accounts[], int countAccounts, int *alert){

    char recipientAccountIndex = searchAccount(user, accounts, countAccounts);
    if (recipientAccountIndex == -1){
        *alert = 4;
        return;
    } 
    // recipient's pointer
    Account *recipient = &accounts[recipientAccountIndex];

    printf("Recipient: %s", recipient->name);
    pauseScreen();

    printf("*Enter '-1' to cancel the transaction.\n");
    while (true){
        float tfAmount = getFloatInput("Enter transfer amount: $");
        if (tfAmount < 0){ // if tf amount less than 0, or -1 or less. exit.
            printf("*Transaction cancelled.");
            pauseScreen();
            *alert = 4;
            return;
        }
        if (tfAmount > user->balance){ // balance must be sufficient
            printf("*Insufficient balance!\n");
            continue;
        }
        if (tfAmount == 0){
            printf("*Transfer amount should be more than $0\n");
            continue;
        }

        // later make 3 attempts if wrong pin.
        // if (!verifyPin(user)){
        //     printf("*Wrong PIN! Transaction cancelled.\n");
        //     pauseScreen();
        //     *alert = 3;
        //     return;
        // }

        // transfer balance logic
            // recipient account
        recipient->balance += tfAmount; // increase recipient balance
        // addHistory(user, "TR $%.2f", tfAmount); 
            // user account
        user->balance -= tfAmount; // reduce user balance
        // addHistory(user, "Withdrawn $%.2f", tfAmount);
        printf("Successfully Transfered $%.2f to %s!\n", tfAmount, recipient->name);
        pauseScreen();
        break; 
    }
}

/* USER MENU END */

/* ADMIN MENU*/
void viewAllAccounts(Account *user) {
    clearScreen();
    printf("=== All Accounts ===\n");
    // work on this later
}

/* ADMIN MENU END*/
