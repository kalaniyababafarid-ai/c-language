#include <stdio.h>

int main()
{
	char ch;
	int num;
	
	printf("Enter Nagative(-)/Positive(+) Number: ");
	scanf("%d",&num);
	ch = (num<0)? 'n':'p';
	
	printf("%c",ch);
	
	return 0;
}
//Output:- -1 Daloge To(n) Or 1 Daloge To(p) Output Aayega.