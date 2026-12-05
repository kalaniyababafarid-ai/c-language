#include <stdio.h>

int main()
{
	int quantity;
	float price,total;
	
	printf("Quantity: ");
	scanf("%d",&quantity);
	printf("Price Per Item: ");
	scanf("%f",&price);
	
	total = quantity * price;
	printf("Total bill: .Rs %.2f ",total);
	
	
	
	return 0;
	
}