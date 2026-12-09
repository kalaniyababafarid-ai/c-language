#include <stdio.h>

int x()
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
}

int main()
{
	x();  
	x();   // Dusribar Call Karonge to Fully Menu vali (2 Bar Print) Hoga. 
	
	return 0;
}