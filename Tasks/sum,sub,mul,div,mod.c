#include <stdio.h>

int main()
{
	int 	x=10;
	float	y=5.2;
	int sum,sub,mul,div,mod,exp;
	char	ch='z';
	int a=10,b=5;
	sum = a+b;
	sub = a-b;
	mul = a*b;
	div = a/b;
	mod = a%b;
	exp = 10-3*4/2+6;
	
	
	printf("Sum = %d\n",sum);	/* 15   */
	printf("Sub = %d\n",sub);	/* 5  */
	printf("Mul = %d\n",mul);	/* 50  */
	printf("Div = %d\n",div);	/* 2   */
	printf("Mod = %d\n",mod);	/* 0   */
	printf("Exp = %d\n",exp);	/* 20  */
	return 0;
}