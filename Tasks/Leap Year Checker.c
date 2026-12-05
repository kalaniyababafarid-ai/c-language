#include <stdio.h>

int main()
{
    int year;

    printf("Enter year: ");
    scanf("%d", &year);

    ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0)) ?
    printf("Leap year") :
    printf("Not a leap year");

    return 0;
}

//Output:-
//Enter year: 2024 
//Leap year Enter year: 1900 
//Not a leap year