void handleTransfer(Account *user, Account accounts[], int countAccounts){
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
                return;
            }
            // else is valid
            printf("Recipient: %s", accounts[i].name);
            pauseScreen();
            return;
        }
    }

    printf("Recipient's ID cant be found");
    pauseScreen();
}
