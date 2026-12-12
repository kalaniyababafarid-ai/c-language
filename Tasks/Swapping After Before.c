#include <stdio.h>

int main()
{
	int a=5,b=10,c;   //  [(c ke box me A ki value aajayegi) and (A khali Hojayega to (A me B ki value aajayegi) and 
					  //  ( B Me C ki value store Hojayegi).	
	printf("Before Swapping...!\n");
	printf("a = %d and b = %d",a,b);
	
	c=a;
	a=b;
	b=c;
	
	printf("\nAfter Swapping...!\n");
	printf("a = %d and b = %d",a,b);
	
	return 0;
}
// Output :- Before Swapping...!
//			 a = 5 and b = 10
//			 
//			 After Swapping...!
//			 a = 10 and b = 5