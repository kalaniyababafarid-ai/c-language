#include <stdio.h>

int main()
{
	int totalminutes,hours,remaining;
	
	printf("Total minutes: ");
	scanf("%d",&totalminutes);
	
	hours=totalminutes / 60;
	
	remaining=totalminutes %60;
	
	printf("Hours: %d\n",hours);
	printf("Remaining minutes: %d\n",remaining);
	
	return 0;
}