#include <stdio.h>

int main()
{
   
   int age;
   
   printf("Enter Age:");
   scanf("%d",&age);
   
   (age>=18)? printf("Eligible Vote") : printf("Not Eligible");
	
	return 0;
}
//Output:- Enter Age:20
//		   Eligible Vote