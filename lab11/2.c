#include <stdio.h>

struct Transaction {
    char date[20];
    char type[10];
    int amount;
};

struct Account {
    int accNo;
    char name[50];
    char type[20];
    int balance;
    char created[20];
    char lastTrans[20];
    struct Transaction history[100];
    int transCount;
};

int main() {
    struct Account a[50];
    int n = 0, choice, i;

    while (1) {
        printf("\n1. Create Account\n2. Deposit\n3. Withdraw\n4. Show Account\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 0) break;

        if (choice == 1) {
            printf("Enter Account No: ");
            scanf("%d", &a[n].accNo);
            printf("Enter Name: ");
            scanf("%s", a[n].name);
            printf("Enter Type (Savings/Current/Fixed): ");
            scanf("%s", a[n].type);

            printf("Enter Creation Date: ");
            scanf("%s", a[n].created);

            if (a[n].type[0]=='S') a[n].balance = 1000;
            else if (a[n].type[0]=='C') a[n].balance = 5000;
            else a[n].balance = 10000;

            a[n].transCount = 0;
            printf("Account Created.\n");
            n++;
        }

        else if (choice == 2) {
            int acc, amt;
            printf("Enter Account No: ");
            scanf("%d", &acc);
            printf("Enter amount: ");
            scanf("%d", &amt);
            for (i = 0; i < n; i++)
                if (a[i].accNo == acc) {
                    a[i].balance += amt;
                    printf("Enter date: ");
                    scanf("%s", a[i].lastTrans);

                    a[i].history[a[i].transCount].amount = amt;
                    a[i].history[a[i].transCount].type[0] = 'D';
                    a[i].history[a[i].transCount].type[1] = '\0';

                    int k = 0;
                    while ((a[i].lastTrans[k] != '\0') && k < 19) {
                        a[i].history[a[i].transCount].date[k] = a[i].lastTrans[k];
                        k++;
                    }
                    a[i].history[a[i].transCount].date[k] = '\0';

                    a[i].transCount++;
                }
        }

        else if (choice == 3) {
            int acc, amt;
            printf("Enter Account No: ");
            scanf("%d", &acc);
            printf("Enter amount: ");
            scanf("%d", &amt);

            for (i = 0; i < n; i++)
                if (a[i].accNo == acc) {
                    if (a[i].balance >= amt) a[i].balance -= amt;
                    else printf("Insufficient Balance!\n");

                    printf("Enter date: ");
                    scanf("%s", a[i].lastTrans);

                    a[i].history[a[i].transCount].amount = amt;
                    a[i].history[a[i].transCount].type[0] = 'W';
                    a[i].history[a[i].transCount].type[1] = '\0';

                    int k = 0;
                    while ((a[i].lastTrans[k] != '\0') && k < 19) {
                        a[i].history[a[i].transCount].date[k] = a[i].lastTrans[k];
                        k++;
                    }
                    a[i].history[a[i].transCount].date[k] = '\0';

                    a[i].transCount++;
                }
        }

        else if (choice == 4) {
            int acc;
            printf("Enter Account No: ");
            scanf("%d", &acc);

            for (i = 0; i < n; i++)
                if (a[i].accNo == acc) {
                    printf("Name: %s\nType: %s\nBalance: %d\n", a[i].name, a[i].type, a[i].balance);
                    printf("Created: %s\nLast Transaction: %s\n", a[i].created, a[i].lastTrans);

                    int j;
                    printf("Transaction History:\n");
                    for (j = 0; j < a[i].transCount; j++)
                        printf("%s %s %d\n",
                               a[i].history[j].date,
                               a[i].history[j].type,
                               a[i].history[j].amount);
                }
        }
    }
    return 0;
}

