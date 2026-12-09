#include <stdio.h>

int main()
{
	int choice;
	char ch;
	
	printf("====Food Menu===\n1.Pizza\n2.Dabeli\n3.Maskaban\n");
do{
	printf("Enter Your Choice: ");
	scanf("%d",&choice);
	
	switch(choice)
	{
		case 1:printf("Pizza \n");
		break;
		case 2:printf("Dabeli \n");
		break;
		case 3:printf("Maskaban \n");
		break;
		
		default :printf("Ghar Jake Khaloo..!");
	}
	printf("Do You want To Continue Order (y/n): ");
	scanf(" %c",&ch);
}while(ch=='y');
	
	return 0;
}
//  Output:-
//====Food Menu===
//  1.Pizza
//  2.Dabeli
//  3.Maskaban
//  Enter Your Choice: 3
//  Maskaban
//  Do You want To Continue Order (y/n): y
//	Enter Your Choice: 1
//	Pizza
//	Do You want To Continue Order (y/n): n
//Stop Ho JayeGa ..
//--------------------------------