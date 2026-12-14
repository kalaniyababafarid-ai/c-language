#include <stdio.h>

int main()
{
	char ch;
	int num;
	
	printf("Enter E/O Number: ");
	scanf("%d",&num);
	
	ch = (num%2==0)? 'E':'O';
	
	printf(" %c",ch);
	return 0;
}

//Output:- Number Me (Koi Bhi Beki sankhiya daloge to(E) Aayega 
//		 Or Aekki daloge to(O) Aayega) .