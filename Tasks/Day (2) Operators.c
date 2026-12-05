#include<stdio.h>
int main()
{
	int x=9;
	float y=9.8;
	int sum,sub,mul,div,mod,exp;
	char ch='k';
	int a=4,b=2;
	sum = a+b;//5
	sub = a-b;//1
	mul = a*b;//6
	div = a/b;//
	mod = a%b;//
	exp = 2-3*2/2+3;
	char ch1;
//	ch ='t'
	
	ch1 = !(1==1)? 't' : 'f';
	printf("%c",ch1);//f
	
	/*
ASCII: 
	printf("sum = %d\n",sum);
		printf("sub = %d\n",sub);
			printf("mul = %d\n",mul);
			printf("div = %d\n",div);
			printf("mod = %d\n",mod);
				printf("exp = %d\n",exp);
								*/
				
				//printf("%d\n",'a'>'A');
	
	/* 
	operators:
=> assignment (=,+=,-=,*=,/=,%=)
=> arithmetic (+,-,*,/,%(mod,modulo,moodulus)	
=> comparison/conditional/relational: (<,>,<=,>=,==,!=)
=> logical : (&& , || , !)
&&
T T => T 
T F => F
F T => F
F F => F

||

T T => T 
T F => T
F T => T
F F => F

! 

!1==1 ==> 0
=> Ternary

	(condition)? "code truepart" : "code falsepart"

=> increment/decrement(++,--)
9 ==>--x==>++9==>10
x++==> 9===> 10

		*/
	
//	sizeof(datatype)//int 4,float 4, double 8, char 1 byte
/*
printf("%i\n",sizeof(x));//4
printf("%i\n",sizeof(y));//4
printf("%i",sizeof(char));//1
printf("\n%i",sizeof(double));//8

*/
	return 0;
}