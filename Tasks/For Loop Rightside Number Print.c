#include <stdio.h>

int main()

{
	int num;
	
	for(num=1; num<=10; num++)
	{
		if(num==6)
		{
			break;
		}
		printf("%d ",num);
	}
	
	return 0;
}
//Output:- 1 2 3 4 5 Aayega
// 		if me jo bhi dalo ge ustak Jayega 