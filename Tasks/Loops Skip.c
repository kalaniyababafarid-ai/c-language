#include <stdio.h>

int main()
{
	int num;
	
	for(num=1; num<=10; num++)
	{
		if(num==6 || num==7 || num==8)
		{
//			break;//Jo Break LagaDunga To 1To5 Number Printe Honge.
	/**/    continue;//Jo continue LagaDunga To 1To10 Par 6 Skip Ho Jayega.
		}
		printf("%d ",num); 
	}
	return 0;
}
//Output:- 1 To 10 Par(6) Skip ho jayega Fir continue Chalega.
//  Muje (3) Number Skip Karna He To (||) Laga denge sab me.*****
