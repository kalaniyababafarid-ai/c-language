#include <stdio.h>

int main()
{
	int r,c;
	
	for(r=1; r<=3; r++)
	{
		for(c=1; c<=r; c++)
		{
			printf("* ");
		}
			printf("\n");
	}
	
	int r1,c1;
	
	for(r1=3; r1>=1; r1--) //Ulta Start Karna he To ((3Any) karo pehle, (>)Badlo,(--)Ye 3 Wo Khas Badlo.)
	{
		for(c1=1; c1<=r1; c1++)
		{
			printf("* ");
		}
			printf("\n");
	}
	return 0;
}
//Output:-  * 		Pehle Up Se Start Hoga Print Hoga.
//		  	* * 
//		  	* * *
//		 	 OR
//		  	* * *		Badme 3 Se Start Hoga Print Hoga.
//		  	* *
//		  	*