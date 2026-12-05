#include <stdio.h>

int main()
{
	int cartamt=5000,coupon=50,gst=20,finalbill;
	int total,prime;
	
	finalbill=5000+20; //5020
	if(finalbill<5000)
	{
		printf("Charge Delivery\n");
	}
	else
	{
		if(coupon)
		{
		  total=finalbill-coupon; //4970
			if(total<4000)
			{
				printf("Charge\n");	
			}
			else if(prime) // (!)Karonge To FewDay vala Print Hoga
			{
				printf("OneDay Delivery\n");
			}
			else
			{
				printf("FewDay Delivery\n");
			}
		}
		else
		{
			printf("Free Delivery\n");
		}
		
	}
	
	return 0;
}
//Output:-OneDay Delivery OR Jo Prime Ke AAge(!) Lagadu To FewDay Delivery Print Hoga.