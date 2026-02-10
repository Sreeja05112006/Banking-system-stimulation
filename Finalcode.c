#include<stdio.h>
#include<time.h>
#include<conio.h>
#include<string.h>
#include<stdlib.h>
char name[50];
int dip_amt,with_amt,trans_amt,amt=0,acc_no,count=0;

void menu();
void deposit_money();
void withdraw_money();
void transfer_money();
void account_details();
void transaction_details();
void last_details();
void divider()
{
    int i;
    for(i=0;i<50;i++){
        printf("-");
    }
    printf("\n");
}
int main()
{
    FILE *ptr=fopen("Account.txt","w");
    if(!ptr){
        printf("Error: Cound not open file\n");
        return 1;
    }
    fclose(ptr);

    printf("         ## WELCOME TO THE BANK SYSTEM ##      \n");
    printf("\n         -- Created by SREEJA PERUMANDLA     \n");

    printf("\nEnter your name : ");
    fgets(name, sizeof(name),stdin);

    printf("Enter your account no : ");
    scanf("%d",&acc_no);

    printf("Enter initial deposit amount : ");
    scanf("%d",&amt);

    while(1)
    {
        menu();
        int choice;
        printf("Enter your choice : ");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
            system("cls");
            deposit_money();
            break;
            case 2:
            system("cls");
            withdraw_money();
            break;
            case 3:
            system("cls");
            transfer_money();
            break;
            case 4:
            system("cls");
            account_details();
            break;
            case 5:
            system("cls");
            transaction_details();
            break;
            case 6:
            system("cls");
            last_details();
            exit(0);
            default:
            printf("INVALID CHOICE !!!!");
            break;
        }
    }
    return 0;
}

void menu()
{
    system("cls");
    printf("   ***** MAIN MENU *****   \n");
    divider();
    printf("\n1.Deposit money\n");
    printf("2.Withdraw money\n");
    printf("3.Transfer money\n");
    printf("4.Account Details\n");
    printf("5.Transaction Details\n");
    printf("6.Exit\n");
}

void deposit_money() {
    time_t tm;
    time(&tm);
    printf("  ##### DEPOSITING MONEY #####   \n");
    divider();
    printf("\nEnter the amount: \n");
    scanf("%d", &dip_amt);
    while (getchar() != '\n');
    amt = amt+dip_amt;
    FILE *ptr = fopen("Account.txt", "a");
    if (ptr != NULL) {
        fprintf(ptr, "Deposited: Rs%d | Date/Time: %s", dip_amt, ctime(&tm));
        fclose(ptr);
    } else {
        printf("Error opening file for transaction logging.\n");
    }
    printf("MONEY DEPOSITED SUCCESSFULLY!!!\n");
    printf("Rs%d has been deposited to your account.\n", dip_amt);
    printf("Date/Time of transaction: %s", ctime(&tm));
    printf("Current Balance: %d\n", amt);
    count++;
    printf("Press Enter to continue...\n");
    getchar();  
}
void withdraw_money()
{
    time_t tm;
    time(&tm);
    printf("  ##### WITHDRAW MONEY #####   \n");
    divider();
    printf("\nEnter the amount: \n");
    scanf("%d",&with_amt);
    while (getchar() != '\n'); 
    if(amt<with_amt){
        printf("Withdrawal failed:Insufficient bank balance!!\n");
        printf("Your current balance is: %d",amt);
    }else{
    amt = amt-with_amt;
    FILE *ptr = fopen("Account.txt", "a");
    if (ptr != NULL) {
        fprintf(ptr, "Withdrawn : Rs%d | Date/Time: %s", with_amt, ctime(&tm));
        fclose(ptr);
    } else {
        printf("Error opening file for transaction logging.\n");
    }
    printf("MONEY WITHDRAWN SUCCESSFULLY!!!   \n");
    printf("Rs%d has been withdrawn from your account \n",with_amt);
    printf("Date /time of transaction %s \n", ctime(&tm));
    printf("Current Balance: %d\n",amt);
    count++;
    }
    getchar();

    printf("Press Enter to continue...\n");
    getchar();
}

void transfer_money()
{
    int ac;
    time_t tm;
    time(&tm);

    printf("  ##### TRANSFERRING MONEY #####   \n");
    divider();
    printf("Enter the amount: ");
    scanf("%d", &trans_amt);
    while (getchar() != '\n');

    printf("Enter the account number to transfer money: ");
    scanf("%d", &ac);
    while (getchar() != '\n');

    if (amt < trans_amt) {
        printf("You don't have sufficient bank balance!!\n");
    } else {
        amt = amt-trans_amt;

        FILE *ptr = fopen("Account.txt", "a");
        fprintf(ptr, "Transferred: Rs%d to Account %d | Date/Time: %s", trans_amt, ac, ctime(&tm));
        fclose(ptr);

        printf("MONEY TRANSFERRED SUCCESSFULLY!!!\n");
        printf("Rs%d has been transferred to account %d.\n", trans_amt, ac);
        printf("Date/Time of transaction: %s", ctime(&tm));
        printf("Current Balance: %d\n", amt);
        count++;
    }
    getchar(); 
}

void account_details()
{
    int i;
    printf("  ##### ACCOUNT DETAILS #####   \n");
    divider();
    printf("Name : %s\n",name);
    printf("Account No : %d\n",acc_no);
    printf("Total balance = %d\n",amt);
    printf("No.of transactions made through this account : %d\n",count);
    printf("Press any key......");
    getchar();
    getchar();
}

void transaction_details()
{
    FILE *ptr = fopen("Account.txt", "r");

    printf("  ##### TRANSACTION DETAILS #####   \n");
    divider();

    if (ptr == NULL) {
        printf("No recent transactions.\n");
    } else {
        char c = fgetc(ptr);
        if (c == EOF) {
            printf("No recent transactions.\n");
        } else {
            printf("Transaction History:\n");
            do {
                putchar(c);
                c = fgetc(ptr);
            } while (c != EOF);
        }
        fclose(ptr);
    }

    printf("\nPress any key to continue...\n");
    getchar();
    getchar(); 
}
void last_details()
{
    printf("Name : %s\n",name);
    printf("Account no : %d\n",acc_no);
    printf("Current balance : %d\n",amt);
    printf("Thank you for you using our services!!");
    memset(name, 0,sizeof(name));
    acc_no=0;
    amt=0;
    count=0;
    getchar();
    printf("Press any key to exit.....");
    getchar();
}