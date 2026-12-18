#include <stdio.h> 
int main()					
{									 //         col1 col2 col3
	int a[2][3]={{1,2,3},{4,5,6}};   //   row1    1    2    3
	int a1[2][3]={{7,8,6},{8,9,10}};  //   row2	  4	   5    6
									 
	for(int r=0; r<2; r++)			 
	{
		for(int c=0; c<3; c++)
		{
			printf("%d ",a[r][c]);
		
		}
		printf("\n");
	}
	
	for(int r=0; r<2; r++)			 
	{
		for(int c=0; c<3; c++)
		{
			printf("%d ",a1[r][c]);
		
		}
		printf("\n");
	}
	return 0;
}