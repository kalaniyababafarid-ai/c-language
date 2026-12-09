#include <stdio.h>
int y=-1;
		//	when function prints ==>Call it()
		//	when function returns ==>Chele print KArana hoto) Printf in() 
void abc()
{
	int x=7;
	char ch='B';
	float f1=12.50;
	
	printf("%d %c %f ",x,ch,f1);
}
int getX()
{
	int x=90;
	  
	  return x;
}
char getch()
{
	char ch='p';
	return ch;
}
int main()
{
	abc();
	printf("%d",getX());
	printf("%c",getch());
	getch();
	return 0;
}
//Output:- 7 B 12.500000 90p

