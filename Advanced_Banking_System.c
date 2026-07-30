#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct{
    char name[50];
    int accountno;
    int pin;
    float balance;
}Account;

void createaccount();
void login();
void deposit(Account *a, float amount);
void withdraw(Account *a, float amount);
void updateAccount(Account a);
void logTransaction(int accountNo, char type[], float amount);

int main(){

    int choice = 0;
    do{
    printf("--------WELCOME TO SBI BANK--------\n");
    printf("1. Create Account\n");
    printf("2. Login\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
    scanf("%d",&choice);

    switch(choice){
        case 1:
            createaccount();
            break;
        case 2:
            login();
            break;
        case 3:
            return 1;
            break;
        default:
            printf("Invalid choice\n");
            break;
    }
    }while(choice != 3);

    return 0;
}
void createaccount() {
    Account a;
    FILE *pFile = fopen("accounts.data", "ab"); // append binary
    if(pFile == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &a.accountno);

    getchar(); // clear newline left by scanf
    printf("Enter Account Holder Name: ");
    fgets(a.name, sizeof(a.name), stdin);
    a.name[strcspn(a.name, "\n")] = '\0'; // remove trailing newline

    printf("Set 4-digit PIN: ");
    scanf("%d", &a.pin);

    printf("Enter Initial Deposit: ");
    scanf("%f", &a.balance);

    fwrite(&a, sizeof(Account), 1, pFile);
    fclose(pFile);

    printf("\nAccount created successfully!\n");
}
void login(){
    int accno,pin;
    Account a;
    FILE *pFile = fopen("accounts.data", "rb");
    if(pFile == NULL) {
        printf("No accounts found!\n");
        return;
    }
    printf("Enter your Account number: ");
    scanf("%d",&accno);
    printf("Enter PIN: ");
    scanf("%d",&pin);
    int found = 0;
    while(fread(&a,sizeof(Account),1,pFile)){

        if(a.accountno == accno && a.pin == pin){
            found = 1;
            printf("\nLogin successful! Welcome %s\n", a.name);

            int choice;
            do {
                printf("\n--- Banking Menu ---\n");
                printf("1. Deposit\n");
                printf("2. Withdraw\n");
                printf("3. View Balance\n");
                printf("4. Logout\n");
                printf("Enter choice: ");
                scanf("%d", &choice);
                float amount;
                switch(choice) {
                    case 1:
                        printf("Enter amount to deposit: ");
                        scanf("%f", &amount);
                        deposit(&a, amount);
                        updateAccount(a);
                        break;
                    case 2:
                        printf("Enter amount to withdraw: ");
                        scanf("%f", &amount);
                        withdraw(&a, amount);
                        updateAccount(a);
                        break;
                    case 3:
                        printf("Current Balance: %.2f\n", a.balance);
                        break;
                    case 4:
                        printf("Logging out...\n");
                        break;
                    default:
                        printf("Invalid choice!\n");
                }
            }while(choice != 4);
            break;
        }
    }
    if(!found){
             printf("Invalid account number or PIN!\n");
        }
    fclose(pFile);
}
void deposit(Account *a, float amount) {
    a->balance += amount;
    logTransaction(a->accountno, "Deposit", amount);
    printf("Deposited %.2f successfully. New Balance: %.2f\n", amount, a->balance);
}
void withdraw(Account *a, float amount){
    if(amount>a->balance){
        printf("Insufficient Funds\n");
        return;
    }
    a->balance -= amount;
    logTransaction(a->accountno, "Withdraw", amount);
    printf("Withdrawn %.2f successfully. New Balance: %.2f\n", amount, a->balance);
}
void logTransaction(int accountNo, char type[], float amount){
    FILE *logfile = fopen("transactions.txt", "a");
    if(logfile == NULL) {
        printf("Error opening transaction log!\n");
        return;
    }
    time_t now = time(NULL);
    char *timestamp = ctime(&now);
    timestamp[strcspn(timestamp,"\n")] = '\0';

    fprintf(logfile, "[%s] | Account: %d | %s: %.2f\n",
            timestamp, accountNo, type, amount);

    fclose(logfile);
}
void updateAccount(Account a){
    FILE *pFile = fopen("accounts.data","rb+");
    Account temp;
    if(pFile == NULL) {
        printf("Error opening file!\n");
        return;
    }
    while(fread(&temp,sizeof(Account),1,pFile)){
        if(temp.accountno == a.accountno) {
            fseek(pFile, -(long)sizeof(Account),SEEK_CUR);
            fwrite(&a, sizeof(Account),1,pFile);
            break;
        }
    }
    fclose(pFile);
}