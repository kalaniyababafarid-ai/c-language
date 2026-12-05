#include <stdio.h>

int main()
{
	int mark1,mark2,mark3,total;
	float average;
	
	printf("Enter Three Number Choice: ",mark1,mark2,mark3);
	scanf("%d%d%d",&mark1,&mark2,&mark3);
	
	total=mark1 + mark2 + mark3;
	
	average =total /3.0;
	
	printf("Total marks: %d\n",total);
	printf("Average marks: %f\n",average);
	
	
	return 0;
	
}