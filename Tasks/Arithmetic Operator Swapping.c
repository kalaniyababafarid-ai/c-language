#include <stdio.h>

int main()
{
	int a=12,b=30;
	
	printf("Befor Swapping...!!\n");
	printf("a= %d and b= %d",a,b);
	
	a=a+b; //12+30= 42
	b=a-b; //42-30= 12
	a=a-b; //42-12= 30
	
	printf("\nAfter Swapping..!!\n");
	printf("a= %d and b= %d",a,b);	
	
	return 0;
}
// Output:- Before Swapping..!
//			  a= 12 and b= 30
//
//			After Swapping..!
//			  a= 30 and b= 12
		  
			  