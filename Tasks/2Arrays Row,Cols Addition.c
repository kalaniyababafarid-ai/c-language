#include <stdio.h>

int main()		// Row/Col Ki (2Bar) Value Print Karaneke Liye. And 
{				// (Addition Bhi (+) Karaneke Liye.
	int arr[2][3]={{2,3,4},{5,6,7}};
	int arr1[2][3]={{11,12,13},{14,15,16}};
	
	for(int r=0; r<2; r++)
	{
		for(int c=0; c<3; c++)
		{
			printf("%d ",arr[r][c]);
		}
		printf("\n");
	}
	for(int r=0; r<2; r++)
	{
		for(int c=0; c<3; c++)
		{
			printf("%d ",arr1[r][c]);
		}
		printf("\n\n");
	}
	for(int r=0; r<2; r++)
	{
		for(int c=0; c<3; c++)
		{
			printf("%d ",arr[r][c]+arr1[r][c]);
		}
		printf("\n");
	}
	
	return 0;
}