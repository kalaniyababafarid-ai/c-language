#include <stdio.h>

int t2(int x)
{
	if(x<=5)
	{
		printf("%d",x);
		t2(x+1);
	}
}
int main()
{
	t2(1);
	
	return 0;
}