#include <stdio.h>

int main(void) {
    int choice;

    do {
        printf("\n=== Bus Fare System ===\n");
        printf("1. Fare chart\n");
        printf("2. Count passengers\n");
        printf("3. Exit\n");
        printf("4. Daily collection\n");
        printf("5. Bus Seat Map\n");
        printf("6. Fare Ladder\n");
        printf("7. Hollow Ticket Border\n");
        printf("Enter your choice: ");

        int scan_result = scanf("%d", &choice);
        if (scan_result == EOF) {
            break;
        }
        if (scan_result != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            choice = -1;
        }

        switch (choice) {
            case 1: {
                int stop;
                int fare;
                printf("\n--- Fare Chart ---\n");
                for (stop = 1; stop <= 10; stop++) {
                    fare = 10 + (stop - 1) * 4;
                    printf("Stop %2d: %d\n", stop, fare);
                }
                break;
            }

            case 2: {
                int entry = -1;
                int passengers = 0;
                int status;
                printf("\n--- Count Passengers ---\n");
                printf("Enter 1 for each passenger (0 to finish): ");
                while ((status = scanf("%d", &entry)) != EOF) {
                    if (status != 1) {
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF) {
                        }
                        printf("Invalid entry. Enter 1 for passenger or 0 to finish: ");
                        continue;
                    }
                    if (entry == 0) {
                        break;
                    }
                    if (entry == 1) {
                        passengers++;
                    } else {
                        printf("Invalid entry. Enter 1 for passenger or 0 to finish: ");
                        continue;
                    }
                    printf("Enter 1 for each passenger (0 to finish): ");
                }
                printf("Total passengers: %d\n", passengers);
                break;
            }

            case 3:
                printf("Exiting program. Goodbye!\n");
                break;

            case 4: {
                int amount = -1;
                int total = 0;
                int count = 0;
                int status;
                printf("\n--- Daily Collection ---\n");
                printf("Enter fare amount (0 to finish): ");
                while ((status = scanf("%d", &amount)) != EOF) {
                    if (status != 1) {
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF) {
                        }
                        printf("Invalid fare. Enter a positive amount (0 to finish): ");
                        continue;
                    }
                    if (amount == 0) {
                        break;
                    }
                    if (amount > 0) {
                        total += amount;
                        count++;
                    } else {
                        printf("Invalid fare. Please enter a positive amount.\n");
                    }
                    printf("Enter fare amount (0 to finish): ");
                }
                printf("Total tickets: %d\n", count);
                printf("Total daily collection: %d\n", total);
                break;
            }

            case 5: {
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
                break;
            }

            case 6: {
                int row;
                int stop;
                int fare;
                printf("\n--- Fare Ladder ---\n");
                for (row = 1; row <= 6; row++) {
                    for (stop = 1; stop <= row; stop++) {
                        fare = 10 + (stop - 1) * 4;
                        if (stop > 1) {
                            printf(" ");
                        }
                        printf("%d", fare);
                    }
                    printf("\n");
                }
                break;
            }

            case 7: {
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
                break;
            }

            default:
                printf("Try again\n");
                break;
        }
    } while (choice != 3);

    return 0;
}
