#include <stdio.h>

int main()
{
    int marks;

    printf("Enter marks: ");
    scanf("%d", &marks);

    (marks >= 35) ? printf("Pass") : printf("Fail");

    return 0;
}
//Output:- Enter marks: 
//		 28 Fail