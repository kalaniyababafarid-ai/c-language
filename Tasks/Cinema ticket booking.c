#include <stdio.h>

int main()
{
	char section;
	int tickets;
	float ticketprice,totalcost;
	
	printf("Section:");
	scanf("%c",&section);
	
	printf("Tickets:");
	scanf("%d",&tickets);
	
	printf("Tickets Price:");
	scanf("%f",&ticketprice);
	
	totalcost=ticketprice * tickets;
	
	printf("Total cost: Rs. %f\n",totalcost);
	
	return 0;
}