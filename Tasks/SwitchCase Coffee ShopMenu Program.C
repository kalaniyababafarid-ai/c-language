#include <stdio.h>

int main()
{
	int choice;
	char ch;
	
	printf("====Coffee Shop====\n1.Cold Coffee\n2.Choklet Coco\n3.Choklet Chips Coco\n4.Rajbary Coco\n");
	
	do{
		printf("Enter Your Choice: ");
	scanf("%d",&choice);
	switch(choice)
	{
		case 1: printf("Cold Coffee \n");
		break;
		
		case 2: printf("Choklet Coco \n");
		break;
		
		case 3: printf("Choklet Chips Coco \n");
		break;
		
		case 4: printf("Rajbary Coco \n");
		break;
		
		default: printf("Tere Ghar Jake Piloo...! \n");
	}
	printf("You Can Continue Order (y/n): ");
	scanf(" %c",&ch);
	}while(ch=='y');
	
	return 0;
}