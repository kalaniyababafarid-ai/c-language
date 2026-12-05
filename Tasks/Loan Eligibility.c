#include <stdio.h>

int main()
{
    int age;
    float salary;

    printf("Enter age: ");
    scanf("%d", &age);

    printf("Enter salary: ");
    scanf("%f", &salary);

    (age >= 21 && age <= 60 && salary >= 25000) ?
    printf("Loan approved") :
    printf("Loan rejected");

    return 0;
}

//Output:-
//Enter age: 30 
//Enter salary: 40000 
//Loan approved


