#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int accNo;
    char name[50];
    char password[20];
    float balance;
    float loan;
};
 // admin funtion
// १. Open Account
void openAccount() {
    FILE *fp = fopen("bank.dat", "ab");
    struct Account acc;

    printf("\nEnter Account No: ");
    scanf("%d", &acc.accNo);
    printf("Enter Name: ");
    scanf(" %[^\n]", acc.name);
    printf("Create Password: ");
    scanf("%s", acc.password);
    printf("Initial Balance: ");
    scanf("%f", &acc.balance);
    acc.loan = 0;

    fwrite(&acc, sizeof(struct Account), 1, fp);
    fclose(fp);
    printf("Account Opened Successfully!\n");
}

// २. Close Account
void closeAccount() {
    FILE *fp = fopen("bank.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    int target, found = 0;
    struct Account acc;

    if (fp == NULL) { printf("No accounts found!\n"); return; }

    printf("\nEnter Account No to Close: ");
    scanf("%d", &target);

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNo == target) found = 1;
        else fwrite(&acc, sizeof(struct Account), 1, temp);
    }
    fclose(fp); fclose(temp);
    remove("bank.dat"); rename("temp.dat", "bank.dat");

    if (found) printf("Account Closed!\n");
    else printf("Account Not Found!\n");
}

// ३. View All User Data
void viewAllUsers() {
    FILE *fp = fopen("bank.dat", "rb");
    struct Account acc;

    if (fp == NULL) { printf("\nNo user data found!\n"); return; }

    printf("\nAccNo | Name | Password | Balance\n");
    printf("------------------------------------\n");
    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        printf("%d | %s | %s | %.2f\n",
               acc.accNo, acc.name, acc.password, acc.balance);
    }
    fclose(fp);
}

// ४. Deposit Money
void adminDeposit() {
    FILE *fp = fopen("bank.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    int target, found = 0;
    float amt;
    struct Account acc;

    if (fp == NULL) { printf("No accounts found!\n"); return; }

    printf("\nEnter Account No: ");
    scanf("%d", &target);
    printf("Enter Deposit Amount: ");
    scanf("%f", &amt);

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNo == target && amt > 0) {
            acc.balance += amt;
            found = 1;
        }
        fwrite(&acc, sizeof(struct Account), 1, temp);
    }
    fclose(fp); fclose(temp);
    remove("bank.dat"); rename("temp.dat", "bank.dat");

    if (found) printf("Deposit Successful!\n");
    else printf("Invalid Account or Amount!\n");
}

// ५. Withdrawal Money
void adminWithdraw() {
    FILE *fp = fopen("bank.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    int target, found = 0;
    float amt;
    struct Account acc;

    if (fp == NULL) { printf("No accounts found!\n"); return; }

    printf("\nEnter Account No: ");
    scanf("%d", &target);
    printf("Enter Withdraw Amount: ");
    scanf("%f", &amt);

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNo == target && amt > 0 && amt <= acc.balance) {
            acc.balance -= amt;
            found = 1;
        }
        fwrite(&acc, sizeof(struct Account), 1, temp);
    }
    fclose(fp); fclose(temp);
    remove("bank.dat"); rename("temp.dat", "bank.dat");

    if (found) printf("Withdraw Successful!\n");
    else printf("Insufficient Balance or Wrong Account!\n");
}

// 6. update account

void updateAccount(){
    FILE *fp = fopen("bank.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    int target, found = 0;
    struct Account acc;

    if (fp == NULL){
        printf("\nNo Account Found!\n");
        return;
    
    }
    printf("\nNo Account Update:");
    scanf("%d", &target);

    while (fread(&acc, sizeof(acc), 1, fp)){
        if(acc.accNo == target){
            printf("\nEnter New Name:");
            scanf("%[^/n]", acc.name);
            printf("\nEnter New Password:");
            scanf("%d", acc.password);
            found = 1;
        }
        fwrite(&acc, sizeof(struct Account), 1, temp);

    }
    fclose(fp), fclose(temp);
    remove("bank.dat");
    rename("temp.dat", "bank.dat");

    if (found) printf("Account Updated!\n");
    else printf("Account Not Found!\n");
}

// 7. Manage Loan

void manageLoan(){
    FILE *fp = fopen("bank.dat", "rb");
    FILE *temp = fopen("temp.dat","wb");
    int target, ch, found = 0;
    float amt;
    struct Account acc;

        if (fp == NULL)
        {
            printf("No account found!\n");
            return;
        }
        

          printf("\nEnter Account No: ");
          scanf("%d", &target);
          printf("1. Give loan 2. pay loan:");
          scanf("%d", &ch);
          printf("Enter Amount:");
          scanf("%f", &amt);


          while(fread(&acc, sizeof(struct Account), 1, fp))
          {
            if(acc.accNo == target && amt > 0){
                if (ch == 1) {
                    found = 1;

                }
                else if (ch == 2 && amt <= acc.loan) {
                    acc.loan -= amt;
                    found = 1;
                }

                
                    
            
                
            }
            fwrite(&acc, sizeof(struct Account), 1, temp);

          }
               fclose(fp); 
               fclose(temp);
               remove("bank.dat");
             rename("temp.dat", "bank.dat");


               if(found) printf("Loan updated sucessfully!\n");
               else printf("Account Not found or invalid Ammount!\n");
    
    
}
// Admin login
void adminLogin()
{
    char pass[20];
    int choice;
     
        printf("\nEnter Admin Password:");
        scanf("%s",pass);

        if (strcmp(pass, "admin123") != 0)
              {
    
                printf("Wrong Password!\n");
                 return;

              }

              while(1){
                printf("\n-----admin login---\n");
                printf("1. open account\n");
                printf("2. closed account\n");
                printf("3. view all user data\n");
                printf("4. deposit money\n");
                printf("5. withdraw money\n");
                printf("6. update account\n");
                printf("7. manage loan\n");
                printf("8. logout\n");
                printf("choose:");
                scanf("%d", &choice);

                if (choice == 1) openAccount();
                else if(choice == 2) closeAccount();
                else if(choice == 3) viewAllUsers();
                else if(choice == 4) adminDeposit();
                else if(choice == 5) adminWithdraw();
                else if(choice == 6) updateAccount();
                else if(choice == 7) manageLoan();
                else if(choice == 8) break;
                else printf("invalid choice!\n");

              }
            }
              int main()
              {
                int choice;
                while (1){
                    printf("\n1. Admin Login\n2.Exist\nchoose:");
                    scanf("%d", &choice);
                    if (choice == 1) adminLogin();
                    else if(choice == 2) break;

                }
                return 0;
              }
            
              



        
    
        

            

