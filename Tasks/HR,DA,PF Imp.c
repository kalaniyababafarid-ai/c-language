#include <stdio.h>

int main()
{
	char name;
	int empcode;
	float basic,hr,da,pf,netsalary;
	
	printf("Enter Name: ");
	scanf("%c",&name);
	
	printf("Enter Empcode: ");
	scanf("%d",&empcode);
	
	printf("basic salary:");
	scanf("%f",&basic);
	hr=basic*0.20;
	da=basic*0.10;
	pf=basic*0.12;
	
	netsalary=basic+hr+da-pf;
	
	printf("Name: %c\nEmpcode: %d\nBasic: %f\nHr: %f\nDa: %f\nPf: %f\nNetsalary: %f\n",name,empcode,basic,hr,da,pf,netsalary);
	
	return 0; 
}