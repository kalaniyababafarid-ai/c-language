#include <stdio.h>

int main(void) {
    char t;
    int h;
    int f;

    printf("Enter vehicle type (T for Two-wheeler, F for Four-wheeler): ");
    scanf(" %c", &t);

    printf("Enter parked hours: ");
    scanf("%d", &h);

    if (h < 1) {
        printf("Error: Parked hours must be at least 1.\n");
    } else if (t == 'T') {
        f = (h - 1) * 10;
        printf("Parking fee: Rs. %d\n", f);
    } else if (t == 'F') {
        f = (h - 1) * 30;
        printf("Parking fee: Rs. %d\n", f);
    } else {
        printf("Error: Invalid vehicle type.\n");
    }

    return 0;
}
