#include <stdio.h>
struct students
{
	int age;
	float marks;
	char name[4];
};
int main()
{
	struct students s1;
	
	scanf("%d",&s1.age);
	printf("%d",s1.age);
	
	scanf("%f",&s1.marks);
	printf("%f",s1.marks);
	
	scanf("%s",&s1.name);
	printf("%s",s1.name);
	return 0;
}
// Output:- 21
//			21
//			90
//			90.000000
//			Babafarid
//			Babafarid