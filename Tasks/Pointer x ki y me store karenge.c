#include <stdio.h>
//  (*)Values Bolte He.
//  (&)Address Bolte He.

int main()
{
	int x=5;
	int *y;
	y=&x;
	
	printf("Address on x = %d\n",y); //Nahi denge value To Aese aayega.
	printf("Address on x = %d",*y);    // *(Value Denge To Print Hoga)
	 
	
	return 0;
}