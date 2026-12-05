#include <stdio.h>

int main()
{
    int a, b;

    printf("Price on Site A: ");
    scanf("%d", &a);

    printf("Price on Site B: ");
    scanf("%d", &b);

    (a < b) ? printf("Cheaper price: %d", a) :
              printf("Cheaper price: %d", b);

    return 0;
}
//Output:- Price on Site A: 799 
//		 Price on Site B: 749 
//		 Cheaper price: 749
		 
		 