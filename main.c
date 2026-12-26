#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_HISTORY 300
#define MAX_LEN 50

float depositFunction(float balance);
float withdrawFunction(float balance);
void greet(float balance);
void clearScreen(void);
void alertFunc(int alertID, float balanceDiff);
void transactionHistory(int countHistory, char history[]);

int main() {

    float balance = 0.0f;
    float oldBalance = 0.0f;
    float balanceDiff = 0.0f;
    int choice = 0;
    bool invalidChoice = false;
    int alert = 0;
    bool programOver = false;
    bool isLogin = false;
    bool hasError = false;
    bool rememberMe = true;
    char history[MAX_HISTORY][MAX_LEN] = {};
    int countHistory = 0;

    // login data
    char accId[30] = "";
    char accPassword[30] = "";

    // actual data
    char userId[] = "nagatsuDev";
    char userPassword[] = "nagatsu123";

    do{
        if (rememberMe){
            break;
        }
        
        clearScreen();
        printf("Hello Welcome\n");

        if (hasError){
            printf("*Invalid ID or Password! Please try again.\n");
        }

        printf("Account ID: ");
        fgets(accId, sizeof(accId), stdin);
        accId[strcspn(accId, "\n")] = '\0'; 
    
        printf("Password: ");
        fgets(accPassword, sizeof(accPassword), stdin);
        accPassword[strcspn(accPassword, "\n")] = '\0';
        
        if (strcmp(accId, userId) == 0 && strcmp(accPassword, userPassword) == 0)
        {
            isLogin = true;
        } else {
            hasError = true;
        }
    } while (!isLogin);    

    
    while (true){
        clearScreen();
        /* code */
        printf("*** Welcome to Minibank! ***\n");
        printf("Balance: $%.2f\n", balance);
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
                oldBalance = balance;
                balance = depositFunction(balance);
                balanceDiff = balance - oldBalance;
                if (countHistory < MAX_HISTORY) {
                    snprintf(history[countHistory], sizeof(history[countHistory]), "Deposited $%.2f", balanceDiff);
                    countHistory++;
                }
                alert = 1;
            break;
            
            case 2:            
                oldBalance = balance;
                balance = withdrawFunction(balance);
                balanceDiff = oldBalance - balance;
                if (countHistory < MAX_HISTORY) {
                    snprintf(history[countHistory], sizeof(history[countHistory]), "Withdrawn $%.2f", balanceDiff);
                    countHistory++;
                }
                alert = 2;
            break;
    
            case 3:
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
        scanf("%f", &depositAmount);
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
        scanf("%f", &withdrawAmount);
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
