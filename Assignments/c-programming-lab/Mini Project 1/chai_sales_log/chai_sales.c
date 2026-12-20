#include <stdio.h>

#define DAYS 7
#define ITEMS 3

void clear_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int main(void) {
    int sold[DAYS][ITEMS] = {0};
    int price[ITEMS] = {10, 15, 12};
    const char *item_names[ITEMS] = {"Tea", "Coffee", "Samosa"};
    FILE *fp;
    int choice = 0;
    int d, i;

    /* Load previously saved sales data if sales.txt exists */
    fp = fopen("sales.txt", "r");
    if (fp == NULL) {
        printf("No saved sales file found. Starting with zeros.\n");
    } else {
        int read_ok = 1;
        for (d = 0; d < DAYS && read_ok; d++) {
            for (i = 0; i < ITEMS; i++) {
                if (fscanf(fp, "%d", &sold[d][i]) != 1 || sold[d][i] < 0) {
                    read_ok = 0;
                    break;
                }
            }
        }

        if (fclose(fp) != 0) {
            printf("Warning: Could not close sales.txt properly.\n");
        }

        if (!read_ok) {
            printf("Error: Invalid or incomplete data in sales.txt. Starting with zeros.\n");
            for (d = 0; d < DAYS; d++) {
                for (i = 0; i < ITEMS; i++) {
                    sold[d][i] = 0;
                }
            }
        } else {
            printf("Sales data loaded from sales.txt.\n");
        }
    }

    do {
        printf("\n=== Chai Stall Sales Log ===\n");
        printf("1. Add Today's Sales\n");
        printf("2. Weekly Report\n");
        printf("3. Save Sales\n");
        printf("4. Exit\n");
        printf("5. Bar Chart\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                printf("\nEnd of input reached. Exiting.\n");
                break;
            }
            clear_input();
            printf("Invalid choice. Please enter a number from 1 to 5.\n");
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: {
                int day;
                int temp[ITEMS];
                int all_valid = 1;

                printf("Enter day number (1-%d): ", DAYS);
                if (scanf("%d", &day) != 1) {
                    if (!feof(stdin)) {
                        clear_input();
                    }
                    printf("Invalid day. Please enter a number from 1 to %d.\n", DAYS);
                    break;
                }

                if (day < 1 || day > DAYS) {
                    printf("Invalid day. Please enter a day from 1 to %d.\n", DAYS);
                    break;
                }

                for (i = 0; i < ITEMS; i++) {
                    while (1) {
                        printf("Enter %s quantity: ", item_names[i]);
                        if (scanf("%d", &temp[i]) != 1) {
                            if (feof(stdin)) {
                                printf("\nInput ended unexpectedly. Sales not updated.\n");
                                all_valid = 0;
                                break;
                            }
                            clear_input();
                            printf("Invalid input. Please enter a non-negative integer.\n");
                            continue;
                        }
                        if (temp[i] < 0) {
                            printf("Quantity cannot be negative. Please try again.\n");
                            continue;
                        }
                        break;
                    }
                    if (!all_valid) {
                        break;
                    }
                }

                if (all_valid) {
                    for (i = 0; i < ITEMS; i++) {
                        sold[day - 1][i] = temp[i];
                    }
                    printf("Sales recorded for Day %d.\n", day);
                }
                break;
            }

            case 2: {
                int weekly_total = 0;
                int best_day = 1;
                int best_rev = 0;

                printf("\n--- Weekly Report ---\n");
                printf("%-5s %-6s %-8s %-8s %s\n", "Day", "Tea", "Coffee", "Samosa", "Revenue");
                printf("-------------------------------------------\n");

                for (d = 0; d < DAYS; d++) {
                    int day_rev = 0;
                    for (i = 0; i < ITEMS; i++) {
                        day_rev += sold[d][i] * price[i];
                    }
                    weekly_total += day_rev;

                    if (d == 0 || day_rev > best_rev) {
                        best_rev = day_rev;
                        best_day = d + 1;
                    }

                    printf("%-5d %-6d %-8d %-8d Rs. %d\n",
                           d + 1, sold[d][0], sold[d][1], sold[d][2], day_rev);
                }

                printf("-------------------------------------------\n");
                printf("Total Weekly Revenue: Rs. %d\n", weekly_total);
                printf("Best Day: Day %d (Rs. %d)\n", best_day, best_rev);
                break;
            }

            case 3: {
                int write_ok = 1;

                fp = fopen("sales.txt", "w");
                if (fp == NULL) {
                    printf("Error: Could not open sales.txt for writing.\n");
                    break;
                }

                for (d = 0; d < DAYS && write_ok; d++) {
                    for (i = 0; i < ITEMS; i++) {
                        if (i > 0 && fprintf(fp, " ") < 0) {
                            write_ok = 0;
                            break;
                        }
                        if (fprintf(fp, "%d", sold[d][i]) < 0) {
                            write_ok = 0;
                            break;
                        }
                    }
                    if (write_ok && fprintf(fp, "\n") < 0) {
                        write_ok = 0;
                    }
                }

                if (ferror(fp)) {
                    write_ok = 0;
                }
                if (fclose(fp) != 0) {
                    write_ok = 0;
                }

                if (write_ok) {
                    printf("Sales data saved successfully to sales.txt.\n");
                } else {
                    printf("Error: Failed to save sales data to sales.txt.\n");
                }
                break;
            }

            case 4:
                printf("Exiting program. Goodbye!\n");
                break;

            case 5: {
                int s;
                printf("\n--- Bar Chart (1 * = Rs. 20) ---\n");
                for (d = 0; d < DAYS; d++) {
                    int day_rev = 0;
                    int stars;
                    for (i = 0; i < ITEMS; i++) {
                        day_rev += sold[d][i] * price[i];
                    }
                    stars = day_rev / 20;

                    printf("Day %d: ", d + 1);
                    for (s = 0; s < stars; s++) {
                        putchar('*');
                    }
                    printf(" (Rs. %d, %d stars)\n", day_rev, stars);
                }
                break;
            }

            default:
                printf("Invalid choice. Please enter a number from 1 to 5.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}
