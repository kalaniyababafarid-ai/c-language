#include <stdio.h>

#define GST_PERCENT 5

int main(void) {
    /* Session 3 - Task 4: Customer information variables */
    int customer_id = 1042;
    float loyalty_points = 245.5f;
    char member_class = 'G';
    double discount_rate = 5.25;

    /* Session 3 - Task 1 & Session 4 - Task 1: Three kirana store items */
    char item1_code = 'W';
    int item1_quantity = 2;
    float item1_rate = 45.50f;

    char item2_code = 'S';
    int item2_quantity = 1;
    float item2_rate = 120.00f;

    char item3_code = 'T';
    int item3_quantity = 3;
    float item3_rate = 30.25f;

    /* Session 3 - Task 2: Float and double precision */
    float shop_target_float = 1234567.89f;
    double shop_target_double = 1234567.89;

    /* Session 3 - Task 3: Constant delivery charge */
    const float DELIVERY_CHARGE = 20.50f;

    /* Session 4 - Task 1: Line totals, subtotal, GST and grand total */
    double line_total1 = item1_quantity * item1_rate;
    double line_total2 = item2_quantity * item2_rate;
    double line_total3 = item3_quantity * item3_rate;
    double subtotal = line_total1 + line_total2 + line_total3;
    double gst = subtotal * GST_PERCENT / 100.0;
    double grand_total = subtotal + gst;

    /* Session 4 - Task 2: Cash payment and change calculator */
    int cash = 500;
    int grand_total_rupees = (int)grand_total;
    int change = cash - grand_total_rupees;
    int notes_100 = change / 100;
    int remaining_change = change % 100;
    int notes_50 = remaining_change / 50;
    remaining_change = remaining_change % 50;
    int coins_10 = remaining_change / 10;

    /* Session 4 - Task 4: Bill number and stock counters */
    int bill_no = 100;
    int stock1 = 20;

    /* Shop banner (Session 2) */
    printf("========================================\n");
    printf("           BABA KIRANA STORE\n");
    printf("          Gariyadhar, Gujarat\n");
    printf("             Ph: 9XXXXXXXXX\n");
    printf("----------------------------------------\n");

    /* Session 3 - Task 4: Customer information block */
    printf("Customer ID: %d\n", customer_id);
    printf("Loyalty Points: %.1f\n", loyalty_points);
    printf("Member Class: %c\n", member_class);
    printf("Discount Rate: %.2f\n", discount_rate);
    printf("----------------------------------------\n");

    /* Invoice heading and column headings (Session 2) */
    printf("              TAX INVOICE\n");
    printf("----------------------------------------\n");
    printf("Item\t\tQty\t\tRate\n");
    printf("----------------------------------------\n");

    /* Session 3 - Task 1: Print three items */
    printf("%c\t\t%d\t\t%.2f\n", item1_code, item1_quantity, item1_rate);
    printf("%c\t\t%d\t\t%.2f\n", item2_code, item2_quantity, item2_rate);
    printf("%c\t\t%d\t\t%.2f\n", item3_code, item3_quantity, item3_rate);
    printf("----------------------------------------\n");

    /* Session 4 - Task 1: Print line totals, subtotal, GST and grand total */
    printf("Item 1 Total: %.2f\n", line_total1);
    printf("Item 2 Total: %.2f\n", line_total2);
    printf("Item 3 Total: %.2f\n", line_total3);
    printf("Subtotal: %.2f\n", subtotal);
    printf("GST: %.2f\n", gst);
    printf("Grand Total: %.2f\n", grand_total);
    printf("----------------------------------------\n");

    /* Session 4 - Task 2: Cash and change breakdown */
    printf("Cash: %d\n", cash);
    printf("Grand Total (Rupees): %d\n", grand_total_rupees);
    printf("Change: %d\n", change);
    printf("Rs. 100 Notes: %d\n", notes_100);
    printf("Rs. 50 Notes: %d\n", notes_50);
    printf("Rs. 10 Coins: %d\n", coins_10);
    printf("----------------------------------------\n");

    /* Session 4 - Task 3: Logical and relational operators (precedence demo) */
    printf("Free Delivery Flag 1: %d\n", subtotal > 250 || cash >= grand_total && item1_quantity >= 3);
    printf("Free Delivery Flag 2: %d\n", (subtotal > 250 || cash >= grand_total) && item1_quantity >= 3);
    printf("----------------------------------------\n");

    /* Session 4 - Task 4: Increment, decrement and assignment operators */
    printf("Bill Number Post Increment: %d\n", bill_no++);
    printf("Bill Number Pre Increment: %d\n", ++bill_no);

    stock1 -= item1_quantity;
    printf("Stock After -= quantity1: %d\n", stock1);
    stock1--;
    printf("Stock After --: %d\n", stock1);
    printf("----------------------------------------\n");

    /* Session 3 - Task 2: Print float and double shop targets */
    printf("Float Shop Target: %.2f\n", shop_target_float);
    printf("Double Shop Target: %.2f\n", shop_target_double);
    printf("----------------------------------------\n");

    /* Session 3 - Task 3: Print bill settings using constants and literals */
    printf("Bill settings: GST=%d%%, Delivery=Rs. %.2f, Type=%c, Message=%s\n",
           GST_PERCENT, DELIVERY_CHARGE, 'R', "Thank you");
    printf("----------------------------------------\n");

    /* Closing message (Session 2) */
    printf("Thank you, visit again\n");
    printf("========================================\n");

    return 0;
}
