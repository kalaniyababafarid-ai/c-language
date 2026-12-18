#include <stdio.h>

int main()     //** Sum = sum + arr[x ya y] karna Padega Last Me; 
{
	int arr[100],sum=0;
	
	printf("===Input Array Number===\n");
	for(int x=0; x<5; x++)
	{
		scanf("%d",&arr[x]);
	}
	
	printf("===Output Array Number===\n");
	for(int y=0; y<5; y++)
	{
		printf("%d",arr[y]);
	}
	
	printf("\n===Sum Array Number===\n");
	for(int x=0; x<5; x++)
	{
		sum=sum + arr[x];
	}
	printf("Sum = %d",sum);
	
}
//===Input Array Number===
//				1
//				2
//				3
//				4
//				5
//===Output Array Number===
// 12345
//===Sum Array Number===
// Sum = 15
//--------------------------------



