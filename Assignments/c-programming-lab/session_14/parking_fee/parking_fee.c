/*
 * File: parking_fee.c
 * Purpose: Calculate parking fees for two-wheelers and four-wheelers.
 * Date: 20/12/2026
 */

#include <stdio.h>

int main(void) {
    char vehicle_type;
    int parked_hours;
    int parking_fee;

    // Read vehicle type.
    printf("Enter vehicle type (T for Two-wheeler, F for Four-wheeler): ");
    if (scanf(" %c", &vehicle_type) != 1) {
        printf("Error: Invalid vehicle type input.\n");
        return 1;
    }

    // Read parked hours.
    printf("Enter parked hours: ");
    if (scanf("%d", &parked_hours) != 1) {
        printf("Error: Invalid parked hours input.\n");
        return 1;
    }

    // Validate parked hours.
    if (parked_hours < 1) {
        printf("Error: Parked hours must be at least 1.\n");
        return 1;
    }

    // Calculate parking fee.
    if (vehicle_type == 'T') {
        parking_fee = (parked_hours - 1) * 10;
    } else if (vehicle_type == 'F') {
        parking_fee = (parked_hours - 1) * 30;
    } else {
        printf("Error: Invalid vehicle type. Use T or F.\n");
        return 1;
    }

    // Display final parking fee.
    printf("Parking fee: Rs. %d\n", parking_fee);

    return 0;
}
