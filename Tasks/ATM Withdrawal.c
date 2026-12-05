#include <stdio.h>

int main()
{
    int balance, withdraw;

    printf("Enter balance: ");
    scanf("%d", &balance);

    printf("Enter withdraw amount: ");
    scanf("%d", &withdraw);

    (balance >= withdraw) ?
    printf("Remaining balance: %d", balance - withdraw) :
    printf("Insufficient balance");

    return 0;
}
//Output :- Balance: 5000, 
//	      Withdraw: 2000 
//		  Remaining balance: 3000