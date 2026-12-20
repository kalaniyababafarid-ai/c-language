#include <stdio.h>

int main(void) {
    int choice;
    int stops;
    int fare;
    int passengers;
    int totalPassengers;
    int ticketCount;
    int ticketNumber;
    int ticketFare;
    int totalCollection;
    int highestFare;

    do {
        printf("\n--- Bus Fare Menu ---\n");
        printf("1. Fare chart\n");
        printf("2. Count passengers\n");
        printf("3. Exit\n");
        printf("4. Daily collection\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nStops\tFare\n");
                for (stops = 1; stops <= 20; stops++) {
                    fare = 10 + (stops - 1) * 4;
                    printf("%d\t₹%d\n", stops, fare);
                }
                break;

            case 2:
                totalPassengers = 0;
                printf("\nEnter passengers boarding at stop (0 to stop): ");
                scanf("%d", &passengers);

                while (passengers != 0) {
                    totalPassengers = totalPassengers + passengers;
                    printf("Enter passengers boarding at next stop (0 to stop): ");
                    scanf("%d", &passengers);
                }

                printf("Total passengers: %d\n", totalPassengers);
                break;

            case 3:
                printf("Exiting program.\n");
                break;

            case 4:
                printf("\nEnter number of tickets sold: ");
                scanf("%d", &ticketCount);

                if (ticketCount <= 0) {
                    printf("No tickets sold.\n");
                } else {
                    totalCollection = 0;
                    highestFare = 0;

                    for (ticketNumber = 1; ticketNumber <= ticketCount; ticketNumber++) {
                        printf("Enter fare for ticket %d: ", ticketNumber);
                        scanf("%d", &ticketFare);
                        totalCollection = totalCollection + ticketFare;

                        if (ticketNumber == 1 || ticketFare > highestFare) {
                            highestFare = ticketFare;
                        }
                    }

                    printf("Total collection: ₹%d\n", totalCollection);
                    printf("Highest fare: ₹%d\n", highestFare);
                }
                break;

            default:
                printf("Try again\n");
                break;
        }
    } while (choice != 3);

    return 0;
}
