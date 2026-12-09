#include <stdio.h>

void data()
{
	int a=10;    
	char ch='A';
	float f1=10.5;
	
	printf("%d ",a);
	printf("%c ",ch);
	printf("%f \n",f1);
}
int main()
{
	data();
	data(); // 2 Bar Call() Karenge to (2 Bar) value AAyegi.
	return 0;
}
//Output:- 10 A 10.500000
//		   10 A 10.500000
