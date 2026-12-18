#include <stdio.h>

int main()
{
	int a[5]={11,12,13,14,15};
	
	for(int i=0; i<4; i++)  // Mene 0 And 4 liya he Isiliye (11To15 Print Honge). 
	{						 //* Jo Mene (< ke bajume (=) Hatadiya To 14 Tak Aayega. 
		printf("%d \n",a[i]);
	}
	return 0;
}
//  Output :-  11
//			   12
//			   13
//			   14
