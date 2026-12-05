#include <stdio.h>>

/*    n = b + a - d  */
int main()
{
	double basicsalary,allowance,deduction,netsalary;
	
	printf("Basic Salary: ");
	scanf("%lf",&basicsalary);
	printf("Allowance: ");
	scanf("%lf",&allowance);
	printf("Deduction: ");
	scanf("%lf",&deduction);
	
	netsalary=basicsalary + allowance - deduction;
	
	printf("Net Salary: Rs. %.2f\n",netsalary);
	
	return 0;
}