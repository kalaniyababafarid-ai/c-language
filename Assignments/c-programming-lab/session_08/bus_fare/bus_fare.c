#include <stdio.h>

int fare_for(int stops);

void show_fare_chart(void);
void count_passengers(void);
void daily_collection(void);
void show_seat_map(void);
void show_fare_ladder(void);
void print_ticket_border(void);

void print_discounted(int fare);

int highest_of_three(int a, int b, int c);

int main(void) {
    int choice;
    int mainFare = 86;

    print_discounted(mainFare);
    printf("Main fare: %d\n", mainFare);

    do {
        printf("\n========== BUS FARE MENU ==========\n\n");
        printf("1. Fare Chart\n");
        printf("2. Count Passengers\n");
        printf("3. Exit\n");
        printf("4. Daily Collection\n");
        printf("5. Bus Seat Map\n");
        printf("6. Fare Ladder\n");
        printf("7. Hollow Ticket Border\n");
        printf("8. Highest of Three Fares\n\n");
        printf("Enter your choice: ");

        int scanResult = scanf("%d", &choice);
        if (scanResult == EOF) {
            break;
        }
        if (scanResult != 1) {
            scanf("%*[^\n]");
            choice = -1;
        }

        switch (choice) {
            case 1:
                show_fare_chart();
                break;

            case 2:
                count_passengers();
                break;

            case 3:
                printf("Exiting program.\n");
                break;

            case 4:
                daily_collection();
                break;

            case 5:
                show_seat_map();
                break;

            case 6:
                show_fare_ladder();
                break;

            case 7:
                print_ticket_border();
                break;

            case 8: {
                int fareA;
                int fareB;
                int fareC;
                int highest;

                printf("\n--- Highest of Three Fares ---\n");
                printf("Enter three fares: ");
                if (scanf("%d %d %d", &fareA, &fareB, &fareC) == 3) {
                    highest = highest_of_three(fareA, fareB, fareC);
                    printf("Highest fare: %d\n", highest);
                } else {
                    scanf("%*[^\n]");
                    printf("Invalid input. Please enter three integers.\n");
                }
                break;
            }

            default:
                printf("Try again\n");
                break;
        }
    } while (choice != 3);

    return 0;
}

int fare_for(int stops) {
    return 10 + (stops - 1) * 4;
}

void show_fare_chart(void) {
    int stops;
    int fare;

    printf("\nStops\tFare\n");
    for (stops = 1; stops <= 20; stops++) {
        fare = fare_for(stops);
        printf("%d\t₹%d\n", stops, fare);
    }
}

void count_passengers(void) {
    int passengers;
    int totalPassengers = 0;

    printf("\nEnter passengers boarding at stop (0 to stop): ");
    if (scanf("%d", &passengers) != 1) {
        scanf("%*[^\n]");
        printf("Invalid input.\n");
        return;
    }

    while (passengers != 0) {
        totalPassengers = totalPassengers + passengers;
        printf("Enter passengers boarding at next stop (0 to stop): ");
        if (scanf("%d", &passengers) != 1) {
            scanf("%*[^\n]");
            printf("Invalid input. Stopping count.\n");
            break;
        }
    }

    printf("Total passengers: %d\n", totalPassengers);
}

void daily_collection(void) {
    int ticketCount;
    int ticketNumber;
    int ticketFare;
    int totalCollection;
    int highestFare;

    printf("\nEnter number of tickets sold: ");
    if (scanf("%d", &ticketCount) != 1) {
        scanf("%*[^\n]");
        printf("Invalid input.\n");
        return;
    }

    if (ticketCount <= 0) {
        printf("No tickets sold.\n");
    } else {
        totalCollection = 0;
        highestFare = 0;

        for (ticketNumber = 1; ticketNumber <= ticketCount; ticketNumber++) {
            printf("Enter fare for ticket %d: ", ticketNumber);
            if (scanf("%d", &ticketFare) != 1) {
                scanf("%*[^\n]");
                printf("Invalid input. Stopping daily collection.\n");
                return;
            }
            totalCollection = totalCollection + ticketFare;

            if (ticketNumber == 1 || ticketFare > highestFare) {
                highestFare = ticketFare;
            }
        }

        printf("Total collection: ₹%d\n", totalCollection);
        printf("Highest fare: ₹%d\n", highestFare);
    }
}

void show_seat_map(void) {
    int row;
    int col;

    printf("\n--- Bus Seat Map ---\n");
    for (row = 1; row <= 10; row++) {
        for (col = 0; col < 4; col++) {
            if (row == 1 && col == 1) {
                printf(" XX  ");
            } else if (row == 3 && col == 2) {
                printf(" XX  ");
            } else if (row == 5 && col == 0) {
                printf(" XX  ");
            } else if (row == 10 && col == 3) {
                printf(" XX  ");
            } else {
                printf("%2d%c  ", row, 'A' + col);
            }

            if (col == 1) {
                printf("   ");
            }
        }
        printf("\n");
    }
}

void show_fare_ladder(void) {
    int row;
    int stop;
    int fare;

    printf("\n--- Fare Ladder ---\n");
    for (row = 1; row <= 6; row++) {
        for (stop = 1; stop <= row; stop++) {
            fare = fare_for(stop);
            if (stop > 1) {
                printf(" ");
            }
            printf("%d", fare);
        }
        printf("\n");
    }
}

void print_ticket_border(void) {
    int row;
    int col;

    printf("\n--- Hollow Ticket Border ---\n");
    for (row = 1; row <= 5; row++) {
        for (col = 1; col <= 24; col++) {
            if (row == 1 || row == 5 || col == 1 || col == 24) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void print_discounted(int fare) {
    fare = fare * 75 / 100;
    printf("Discounted fare: %d\n", fare);
}

int highest_of_three(int a, int b, int c) {
    if (a >= b && a >= c) {
        return a;
    }
    if (b >= a && b >= c) {
        return b;
    }
    return c;
}
