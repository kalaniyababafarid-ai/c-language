#include <stdio.h>

int main()
{
	char ch;
	int num;
	
	printf("Enter Number: ");
	scanf("%d",&num);
	
	ch = (num<0)? 'n':(num==0)? 'z':'p';
	
	printf("%c",ch);
	
	return 0;
}
//Output:- jo Me Number me(0) Dalunga To(0<0 (Condition False hogi) To 
//	     Right jayega (0==0(True Hogi) (z) Aayega Jo False Hogi to 'P' Aayega)) 
//	OR
//	Jo Me (Num) Me (Koi Bhi (-) Dalunga to ('n') Hi Output Aayega)
