#include <stdio.h>

int main()
{
    float bill, finalAmount;

    printf("Enter bill amount: ");
    scanf("%f", &bill);

    finalAmount = (bill > 1000) ? bill - (bill * 0.10) : bill;

    printf("Final amount: %.2f", finalAmount);

    return 0;
}
//Output:- Enter bill amount: 1500 
//		 Final amount: 1350.00