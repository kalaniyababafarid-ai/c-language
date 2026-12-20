#include <stdio.h>

#define GST_PERCENT 5

int main(void) {
    /* Item selection and validity variables (Session 5 - Task 3) */
    char item_code = '\0';
    char member = '\0';
    const char *item_name = "Unknown";
    int quantity = 0;
    int is_valid = 0;
    float rate = 0.0f;

    /* Billing and discount variables (Session 5 - Tasks 1, 2, 4) */
    float subtotal = 0.0f;
    int discount_percent = 0;
    float discount_amount = 0.0f;
    float member_discount = 0.0f;
    double taxable_subtotal = 0.0;
    double gst_amount = 0.0;
    double grand_total = 0.0;

    /* Shop banner (Preserved from Session 2) */
    printf("========================================\n");
    printf("           BABA KIRANA STORE\n");
    printf("          Gariyadhar, Gujarat\n");
    printf("             Ph: 9XXXXXXXXX\n");
    printf("----------------------------------------\n");

    /* Step 1: Item selection using switch-case (Task 3) */
    printf("Enter Item Code (A/B/C): ");
    scanf(" %c", &item_code);

    switch (item_code) {
        case 'A':
            item_name = "Rice";
            rate = 80.0f;
            is_valid = 1;
            break;
        case 'B':
            item_name = "Dal";
            rate = 120.0f;
            is_valid = 1;
            break;
        case 'C':
            item_name = "Oil";
            rate = 150.0f;
            is_valid = 1;
            break;
        default:
            printf("Invalid item code\n");
            is_valid = 0;
            break;
    }

    /* Process billing and print invoice only for a valid item code */
    if (is_valid == 1) {
        printf("Enter Quantity: ");
        scanf("%d", &quantity);

        printf("Member? (Y/N): ");
        scanf(" %c", &member);

        /* Step 2: Calculate subtotal */
        subtotal = rate * quantity;

        /* Step 3: Percentage discount using if - else if - else ladder (Task 1) */
        if (subtotal <= 200.0f) {
            discount_percent = 0;
        } else if (subtotal <= 500.0f) {
            discount_percent = 5;
        } else {
            discount_percent = 10;
        }
        discount_amount = subtotal * discount_percent / 100.0f;

        /* Step 4: Membership discount using nested if (Task 2) */
        if (member == 'Y' || member == 'y') {
            if (subtotal > 300.0f) {
                member_discount = 10.0f;
            }
        }

        /* Step 5: Calculate GST after both discounts */
        taxable_subtotal = subtotal - discount_amount - member_discount;
        gst_amount = taxable_subtotal * GST_PERCENT / 100.0;

        /* Step 6: Calculate grand total */
        grand_total = taxable_subtotal + gst_amount;

        /* Step 7: Print the final bill */
        printf("----------------------------------------\n");
        printf("              TAX INVOICE\n");
        printf("----------------------------------------\n");
        printf("Shop Name: BABA KIRANA STORE\n");
        printf("Item Name: %s\n", item_name);
        printf("Item Code: %c\n", item_code);
        printf("Quantity: %d\n", quantity);
        printf("Rate: Rs. %.2f\n", rate);
        printf("Line Subtotal: Rs. %.2f\n", subtotal);
        printf("Discount (%d%%): Rs. %.2f\n", discount_percent, discount_amount);
        printf("Member Discount: Rs. %.2f\n", member_discount);
        printf("Taxable Subtotal: Rs. %.2f\n", taxable_subtotal);
        printf("GST (%d%%): Rs. %.2f\n", GST_PERCENT, gst_amount);
        printf("Grand Total: Rs. %.2f\n", grand_total);
        printf("----------------------------------------\n");
        printf("Thank you, visit again\n");
        printf("========================================\n");
    }

    return 0;
}
