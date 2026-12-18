#include <stdio.h>
union students
{
	int age;
	float marks;
	char name[5];	
};
int main()
{
	union students s1;
	
	scanf("%d",&s1.age);
	printf("%d",s1.age);
	
	scanf("%f",&s1.marks);
	printf("%f",s1.marks);
	
	scanf("%s",&s1.name);
	printf("%s",s1.name);
	
	return 0;
}
// Output:- 20    (Me 20Input KArunga To (20) Print Hoga. 
//			20
//			90			Me Input Karunga
//			90.000000
//			Baba		Me Input Karunga
//			Baba