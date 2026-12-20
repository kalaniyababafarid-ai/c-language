#include <stdio.h>

#define GST_PERCENT 5

int main(void) {
    /* Task 4: Customer information variables */
    int customer_id = 1042;
    float loyalty_points = 245.5f;
    char member_class = 'G';
    double discount_rate = 5.25;

    /* Task 1: Three kirana store items */
    char item1_code = 'W';
    int item1_quantity = 2;
    float item1_rate = 55.50f;

    char item2_code = 'S';
    int item2_quantity = 1;
    float item2_rate = 44.00f;

    char item3_code = 'T';
    int item3_quantity = 3;
    float item3_rate = 120.75f;

    /* Task 2: Float and double precision */
    float shop_target_float = 1234567.89f;
    double shop_target_double = 1234567.89;

    /* Task 3: Constant delivery charge */
    const float DELIVERY_CHARGE = 20.50f;

    /* Shop banner (Session 2) */
    printf("========================================\n");
    printf("           BABA KIRANA STORE\n");
    printf("          Gariyadhar, Gujarat\n");
    printf("             Ph: 9XXXXXXXXX\n");
    printf("----------------------------------------\n");

    /* Task 4: Customer information block */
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

    /* Task 1: Print three items */
    printf("%c\t\t%d\t\t%.2f\n", item1_code, item1_quantity, item1_rate);
    printf("%c\t\t%d\t\t%.2f\n", item2_code, item2_quantity, item2_rate);
    printf("%c\t\t%d\t\t%.2f\n", item3_code, item3_quantity, item3_rate);
    printf("----------------------------------------\n");

    /* Task 2: Print float and double shop targets */
    printf("Float Shop Target: %.2f\n", shop_target_float);
    printf("Double Shop Target: %.2f\n", shop_target_double);
    printf("----------------------------------------\n");

    /* Task 3: Print bill settings using constants and literals */
    printf("Bill settings: GST=%d%%, Delivery=Rs. %.2f, Type=%c, Message=%s\n",
           GST_PERCENT, DELIVERY_CHARGE, 'R', "Thank you");
    printf("----------------------------------------\n");

    /* Closing message (Session 2) */
    printf("Thank you, visit again\n");
    printf("========================================\n");

    return 0;
}
