#include <stdio.h>

int main()
{
	char ch;
	int num;
	
	printf("Enter Number: ");
	scanf("%d",&num);
	
	ch =(num<0)? 'n':'p';
	
	printf("%c",ch);
	return 0;
}
//Output:- koi bhi (-) me dalo ge to (n)aayega./ (+) Dalonge to (p) aayega.