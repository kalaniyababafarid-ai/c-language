#include <stdio.h>

int main()
{
	int   rollno[]={7,8,6,15,21};
	float price[]={10.5,15.60,78.00};
	char  name[] ="Babafarid Kalaniya";
	
	for(int r=0; r<5; r++)
	{
		printf("RollNo [%d]= %d\n",r,rollno[r]);
	}
	printf("\n");
	
	for(int p=0; p<3; p++)
	{
		printf("Price [%d]= %.2f\n",p,price[p]);
	}
	printf("\n");
	
	for(int n=0; n<18; n++)
	{
		printf("Name [%d]= %c\n",n,name[n]);
	}
	return 0;
}
// Output:- RollNo [0]= 7
//			RollNo [1]= 8
//			RollNo [2]= 6
//			RollNo [3]= 15
//			RollNo [4]= 21
//
//			Price [0]= 10.50
//			Price [1]= 15.60
//			Price [2]= 78.00
//
//			Name [0]= B
//			Name [1]= a
//			Name [2]= b
//			Name [3]= a
//			Name [4]= f
//			Name [5]= a
//			Name [6]= r
//			Name [7]= i
//			Name [8]= d
//			Name [9]=
//			Name [10]= K
//			Name [11]= a
//			Name [12]= l
//			Name [13]= a
//			Name [14]= n
//			Name [15]= i
//			Name [16]= y
//			Name [17]= a


