#include <stdio.h>

int main()
{
	int num=123,rem;  
	
	while(num!=0) //	3 Nikal jayega. 12 Hi Rahega,
	{
		rem = num%10; // 12%10  2  Badme 1%10=1
		num = num/10; // 12/10  1  Badme 1%10=0
	}
	printf("rem= %d num=%d",rem,num);
	
	return 0;
}
//Output:- rem=1 num=0 Aayega.