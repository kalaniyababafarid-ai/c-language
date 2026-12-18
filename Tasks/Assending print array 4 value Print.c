#include <stdio.h>
int main()
{
	int a[]={2,67,34,9};
	int temp;
	
	for(int i=0; i<4; i++)      // 0; 0<4; 0++
	{
		for(int j=i+1; j<4; j++) // 1; 1<4; 1++
		{
			if(a[i]>a[j])  // 2 
			{
				temp=a[i];
				a[i]=a[j];
				a[j]=temp;
			}
		}
	}
	for(int i=0; i<4; i++)
	{
		printf("%d ",a[i]);
	}
	return 0;
}