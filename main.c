#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ACCOUNTS 100
#define MAX_HISTORY 300
#define MAX_LEN 50

float depositFunction(float balance);
float withdrawFunction(float balance);
void greet(float balance);
void clearScreen(void);
void alertFunc(int alertID, float balanceDiff);
void transactionHistory(int countHistory, char history[]);
void searchAccount(char accountId[]);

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

int main() {

    float oldBalance = 0.0f;
    float balanceDiff = 0.0f;
    int choice = 0;
    bool invalidChoice = false;
    int alert = 0;
    bool programOver = false;
    bool isLogin = false;
    bool hasError = false;
    bool rememberMe = false;
    int countAccounts = 2;
    int currentAccountIndex = -1;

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
            .accountId = "9001",
            .name = "admin",
            .pin = "999999",
            .role = "admin",
            .balance = 5000.0f,
            .isBlocked = false
        }
    };

    // login data
    char accId[30] = "";
    char accPassword[30] = "";

    // login logic
    do{
        if (rememberMe){
            currentAccountIndex = 0; // change this to i later
            break;
        }
        
        clearScreen();
        printf("Hello Welcome\n");

        if (hasError){
            printf("*Invalid ID or PIN! Please try again.\n");
        }

        printf("Account ID: ");
        fgets(accId, sizeof(accId), stdin);
        accId[strcspn(accId, "\n")] = '\0'; 
    
        printf("PIN: ");
        fgets(accPassword, sizeof(accPassword), stdin);
        accPassword[strcspn(accPassword, "\n")] = '\0';
        
        // Search through all accounts
        for (int i = 0; i < countAccounts; i++){
            if (strcmp(accId, accounts[i].accountId) == 0 && strcmp(accPassword, accounts[i].pin) == 0){
                isLogin = true;
                currentAccountIndex = i; // Save which user logged in
                break;
            }
        }
        
        if (!isLogin){
            hasError = true;
        }

    } while (!isLogin);    

    Account *user = &accounts[currentAccountIndex];
    
    while (true){
        clearScreen();
        /* code */
        printf("*** Welcome to Minibank, %s! ***\n", user->name);
        printf("Balance: $%.2f\n", user->balance);
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. View History\n");
        printf("0. Exit\n");
        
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
            printf("Thank you! Good Bye.");
            break;
        }

        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1){
            // Clear bad text input so scanf doesn't loop forever
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            invalidChoice = true;
            continue;
        }
        
        switch (choice)
        {
            case 0:            
                programOver = true;
            break;

            case 1:
                oldBalance = user->balance;
                user->balance = depositFunction(user->balance);
                balanceDiff = user->balance - oldBalance;
                if (user->countHistory < MAX_HISTORY) {
                    snprintf(user->history[user->countHistory], MAX_LEN, "Deposited $%.2f", balanceDiff);
                    user->countHistory++;
                }
                alert = 1;
            break;
            
            case 2:            
                oldBalance = user->balance;
                user->balance = withdrawFunction(user->balance);
                balanceDiff = oldBalance - user->balance;
                if (user->countHistory < MAX_HISTORY) {
                    snprintf(user->history[user->countHistory], MAX_LEN, "Withdrawn $%.2f", balanceDiff);
                    user->countHistory++;
                }
                alert = 2;
            break;
    
            case 3:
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
                int c;
                while ((c = getchar()) != '\n' && c != EOF); // Clear leftover '\n' from scanf            
                getchar(); // Wait for user to press Enter
            break;

            default:
                invalidChoice = true;
            break;
        }
    } 

    return 0;
}

float depositFunction(float balance){
    float depositAmount = 0.0f;

    while (true){
        printf("Enter deposit amount: $");
        if (scanf("%f", &depositAmount) != 1) // take the input, and if input !- 1
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);  // Clear invalid text ("STRING ETC")
            printf("*Invalid input! Please enter a valid number.\n");
            continue;
        }
        
        if (depositAmount <= 0){
            printf("*Deposit amount should more than 0\n");
        } else{
            return balance + depositAmount;
        }
    }
};

float withdrawFunction(float balance) {
    float withdrawAmount = 0.0f;
    while (true)
    {
        printf("Enter withdraw amount: $");

        if (scanf("%f", &withdrawAmount) != 1) // take the input
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF); // Clear invalid text ("STRING ETC")
            printf("*Invalid input! Please enter a valid number.\n");
            continue;   
        }
        
        
        if (balance < withdrawAmount){
            printf("*Balance insufficient!\n");
        } else {
            return balance - withdrawAmount;
        }
    }
}

void alertFunc(int alertID, float balanceDiff) {
    // alert
    if (alertID == 1){ // alert 1 = deposit successful alert
        printf("*Successfully Deposit $%.2f!\n",balanceDiff);
    } else if (alertID == 2){
        printf("*Successfully Withdraw $%.2f!\n",balanceDiff);
    }
}

void transactionHistory(int countHistory, char history[]) {
    clearScreen();
    printf("=== Transaction History ===\n");
    if (countHistory == 0){
        printf("No transactions yet.\n");
    } else{
        for (int i = 0; i < countHistory; i++){
            printf("%d. %s\n", i+1, history[i]);
        }
    }
    printf("\nPress Enter to return to menu...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Clear leftover '\n' from scanf            
    getchar(); // Wait for user to press Enter
}

void clearScreen(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
};
