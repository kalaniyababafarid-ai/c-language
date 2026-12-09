#include <stdio.h>

void set(int x,float x1,char x2)
{
	printf("\n%i %f %c",x,x1,x2);
}

int main()
{
	set(12,12.5,'f');
	set(-5,10.4,'a');
	set(1,10.5,'r'); 
	return 0;
}