#include <stdio.h>

int main()
{
	int arr[100],sum=0;
	
//  Input Number (Any 5 Number Dalo).	
	printf("===Input Array Numbers==\n");
 	for(int i=0; i<5; i++)
 	{
 		scanf("%d",&arr[i]);
	}
//(Upar Me Jo Number Dalenge Wo hi Aayenge Numbers).
	printf("\n===Output Numbers==\n");
	for(int i=0; i<5; i++)
 	{
 		printf("%d ",arr[i]);
	}

// Sum Number Ke Liye.	
	printf("\n===Sum Numbers==\n");
	for(int i=0; i<5; i++) // sum 0 / arr 1
 	{
 		sum=sum + arr[i]; // 
	}
	printf("sum= %d\n",sum);

// Max Number Ke Liye.	
	printf("\n===Max Numbers==\n");

//Probeblity LeLenge 
//	8,5,4,2,6	
	int max=arr[0]; //8 Ko Sabke sath(* Multiplay)Sabkesath 1ke Bad 1sab Multiplay Hoga. 
	for(int i=0; i<5; i++) 
 	{
 		if(max<arr[i])  // max/arr= 8<5,8<4,8<2,8<6
 		{
 			max=arr[i]; // 8 hi aayega.
		}	
	}
	printf("Max= %d\n",max);
	return 0;
}
// Output:-
//===Input Array Numbers==
//8
//5
//4
//2
//6
//===Output Numbers==
// 8 5 4 2 6
//===Sum Numbers==
//   sum= 25
//
//===Max Numbers==
//   Max= 8



