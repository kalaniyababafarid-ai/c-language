#include <stdio.h>

int main()
{
    int age, price;

    printf("Enter age: ");
    scanf("%d", &age);

    price = (age < 5) ? 0 :
            (age <= 12) ? 100 :
            (age >= 60) ? 150 : 250;

    printf("Ticket price: Rs. %d", price);

    return 0;
}

//Output:-
//Enter age: 65 
//Ticket price: Rs. 150