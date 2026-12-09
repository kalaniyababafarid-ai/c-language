#include <stdio.h>

int t2(int x)
{
	if(x>=1)
	{
		printf("%d",x);
		t2(x-1);
	}
}
int main()
{
	t2(5);
	
	return 0;
}
// Output:- 54321