#include <stdio.h>
int main()
{
	int a[]={45,5,50,5,45,};	//
	int team;
	
	for(int i=0; i<5; i++)
	{
		for(int j=i+1; j<5; j++)
		{
			if(a[i]==a[j])
			{
				printf("%d ",a[i]);
			}
		}
	} 

	
	
	return 0;
}