#include <stdio.h>

int main()
{
    int marks;

    printf("Enter marks: ");
    scanf("%d", &marks);

    (marks >= 75) ? printf("Grade: A") :
    (marks >= 60) ? printf("Grade: B") :
    (marks >= 40) ? printf("Grade: C") :
                    printf("Grade: Fail");

    return 0;
}
//Output:- Enter marks: 68 
//		 Grade: B