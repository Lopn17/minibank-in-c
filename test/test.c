#include <stdio.h>
#include <string.h>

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


int main() {
    
    Account accounts[MAX_ACCOUNTS]; // Array of Account structs
    int countAccounts = 0;          // Tracks how many accounts are stored

    if (countAccounts < MAX_ACCOUNTS) {
        strcpy(accounts[countAccounts].accountId, "1001");
        strcpy(accounts[countAccounts].name, "nagatsu");
        strcpy(accounts[countAccounts].pin, "123456");
        strcpy(accounts[countAccounts].role, "user");
        accounts[countAccounts].balance = 1000;
        accounts[countAccounts].isBlocked = false;
        countAccounts++; // Move to the next empty slot
    }

    printf("Total accounts stored: %d\n\n", countAccounts);

    // we need for loop to display the struct
    for (int i = 0; i < countAccounts; i++) {
        printf("=== Account #%d ===\n", i + 1);
        printf("ID:      %s\n", accounts[i].accountId);
        printf("Name:    %s\n", accounts[i].name);
        printf("PIN:     %s\n", accounts[i].pin);
        printf("Role:    %s\n", accounts[i].role);
        printf("Balance: $%.2f\n", accounts[i].balance);
        printf("Blocked: %s\n\n", accounts[i].isBlocked ? "Yes" : "No");
    }

    // int currentUserIndex = -1;

    // for (int i = 0; i < countAccounts; i++) {
    //     if (strcmp(accId, accounts[i].accountId) == 0 && strcmp(accPassword, accounts[i].password) == 0) {
    //         currentUserIndex = i;
    //         break;
    //     }
    // }

    // // Later, update the logged-in user's balance directly:
    // if (currentUserIndex != -1) {
    //     accounts[currentUserIndex].balance += 50.0f;
    // }


    return 0;
}

/*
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
        .name = "admin",
        .pin = "999999",
        .role = "admin",
        .balance = 5000.0f,
        .isBlocked = false
    }
};

// Match countAccounts to the number of hardcoded accounts
int countAccounts = 2;
*/