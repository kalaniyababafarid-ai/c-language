#include <stdio.h>
int main()				// Jo Muje (2 Hi Value Print  (i<2) Hi Lena (i) Me.
{					    // Jo 4 Value Leni Hoto (i<4) Lena Sirf.
	int a[]={10,2};
	int temp=0;
	
	for(int i=0; i<4; i++)      
	{
		for(int j=i+1; j<4; j++)  
		{
			if(a[i]>a[j])  // a[i]= 12, a[j]=3
			{
				temp=a[i];		// swapping karenge( 3 Baketlenge):-a[i], a[j], temp=0;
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