#include <stdio.h>

#define MONTHS 12
#define HOUSEHOLDS 3

int main(void) {
    /* Task 1: Monthly Electricity Readings - 1D Array */
    int monthly_units[MONTHS] = {
        120, 150, 310, 280, 400, 350,
        220, 180, 330, 290, 410, 260
    };
    int yearly_total = 0;
    double average;

    printf("=== Task 1: Monthly Electricity Readings ===\n");
    for (int i = 0; i < MONTHS; i++) {
        printf("Month %2d: %d units\n", i + 1, monthly_units[i]);
        yearly_total += monthly_units[i];
    }

    average = (double)yearly_total / MONTHS;
    printf("Yearly Total: %d units\n", yearly_total);
    printf("Average Usage: %.2f units\n\n", average);

    /* Task 2: Highest, Lowest and Months Above 300 (Single Loop) */
    int highest = monthly_units[0];
    int highest_month = 1;
    int lowest = monthly_units[0];
    int lowest_month = 1;
    int above_300 = 0;

    for (int i = 0; i < MONTHS; i++) {
        if (monthly_units[i] > highest) {
            highest = monthly_units[i];
            highest_month = i + 1;
        }
        if (monthly_units[i] < lowest) {
            lowest = monthly_units[i];
            lowest_month = i + 1;
        }
        if (monthly_units[i] > 300) {
            above_300++;
        }
    }

    printf("=== Task 2: Highest, Lowest and Months Above 300 ===\n");
    printf("Highest Usage: Month %d - %d units\n", highest_month, highest);
    printf("Lowest Usage: Month %d - %d units\n", lowest_month, lowest);
    printf("Months Above 300 Units: %d\n\n", above_300);

    /* Task 3: Society Electricity Readings - 2D Array */
    int society[HOUSEHOLDS][MONTHS] = {
        {120, 150, 310, 280, 400, 350, 220, 180, 330, 290, 410, 260},
        {100, 200, 250, 300, 350, 400, 150, 180, 220, 270, 320, 370},
        {80, 130, 170, 210, 250, 290, 330, 370, 410, 450, 140, 190}
    };

    printf("=== Task 3: Society Electricity Readings ===\n");
    for (int row = 0; row < HOUSEHOLDS; row++) {
        int row_total = 0;
        printf("Household %d: ", row + 1);
        for (int col = 0; col < MONTHS; col++) {
            printf("%3d ", society[row][col]);
            row_total += society[row][col];
        }
        printf("| Total: %d units\n", row_total);
    }
    printf("\n");

    /* Task 4: Society Monthly Totals and Highest Usage Month */
    // Manual Arithmetic Verification:
    // Month 1: 120 + 100 + 80 = 300 units
    // Month 6: 350 + 400 + 290 = 1040 units
    int highest_society_total = 0;
    int highest_society_month = 1;

    printf("=== Task 4: Society Monthly Totals ===\n");
    for (int col = 0; col < MONTHS; col++) {
        int month_total = 0;
        for (int row = 0; row < HOUSEHOLDS; row++) {
            month_total += society[row][col];
        }
        printf("Month %d: %d\n", col + 1, month_total);

        if (col == 0 || month_total > highest_society_total) {
            highest_society_total = month_total;
            highest_society_month = col + 1;
        }
    }

    printf("Highest Society Usage: Month %d - %d units\n",
           highest_society_month, highest_society_total);

    return 0;
}
