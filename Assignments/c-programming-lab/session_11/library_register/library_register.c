#include <stdio.h>
#include <string.h>

void swap_ints(int *a, int *b);
void find_most_overdue(int *days, int count, int *position);

void print_register(char titles[8][30], char issued_to[8][30]) {
    int i;

    printf("\n========== LIBRARY REGISTER ==========\n\n");
    for (i = 0; i < 8; i++) {
        if (strlen(issued_to[i]) == 0) {
            printf("Shelf %d | %s | Available\n", i + 1, titles[i]);
        } else {
            printf("Shelf %d | %s | %s\n", i + 1, titles[i], issued_to[i]);
        }
    }
}

int main(void) {
    char titles[8][30];
    char issued_to[8][30];
    char search_title[30];
    char member_name[30];
    int i;
    int choice;
    int found;

    /* Session 11 variables */
    int fine_days[8] = {3, 8, 1, 12, 5, 7, 10, 4};
    int *p;
    int total_overdue = 0;
    int total_fine = 0;
    int books_issued = 5;
    int *ptr = &books_issued;
    int most_overdue_position;

    /* Initialize all book titles using strcpy() */
    strcpy(titles[0], "Ocean_Notes");
    strcpy(titles[1], "Silent_Galaxy");
    strcpy(titles[2], "Hidden_Gardens");
    strcpy(titles[3], "Moonlit_River");
    strcpy(titles[4], "Ancient_Maps");
    strcpy(titles[5], "Crystal_Forest");
    strcpy(titles[6], "Golden_Horizon");
    strcpy(titles[7], "Last_Starlight");

    /* Initialize all shelves as empty (available) */
    for (i = 0; i < 8; i++) {
        issued_to[i][0] = '\0';
    }

    /* Session 10 Task 1: Print all book titles and their lengths */
    for (i = 0; i < 8; i++) {
        printf("%s - Length: %zu\n", titles[i], strlen(titles[i]));
    }

    /* Session 11 Task 1: Pointer Arithmetic - Fine Days */
    p = fine_days;

    printf("\n========== FINE DETAILS ==========\n\n");
    for (i = 0; i < 8; i++) {
        printf("Book %d: %d days\n", i + 1, *(p + i));
        total_overdue += *(p + i);
    }

    total_fine = total_overdue * 2;

    printf("\nTotal overdue days: %d\n", total_overdue);
    printf("Total fine: Rs. %d\n", total_fine);

    /* Session 11 Task 2: Pointer Declaration and Dereferencing */
    printf("\n========== POINTER DEMONSTRATION ==========\n\n");
    printf("Books issued: %d\n", books_issued);
    printf("Address: %p\n", (void *)ptr);
    printf("Value through pointer: %d\n", *ptr);
    *ptr = 6;
    printf("Updated books issued: %d\n", books_issued);

    /* Session 11 Task 3: Swap Two Values Using Pointers */
    printf("\n========== ARRAY BEFORE SWAP ==========\n\n");
    for (i = 0; i < 8; i++) {
        printf("%d%s", fine_days[i], (i < 7) ? " " : "\n");
    }

    swap_ints(&fine_days[0], &fine_days[7]);

    printf("\n========== ARRAY AFTER SWAP ==========\n\n");
    for (i = 0; i < 8; i++) {
        printf("%d%s", fine_days[i], (i < 7) ? " " : "\n");
    }

    /* Session 11 Task 4: Find Most Overdue Book Using Pointer Function */
    find_most_overdue(fine_days, 8, &most_overdue_position);

    printf("\n========== MOST OVERDUE BOOK ==========\n\n");
    printf("Book Title: %s\n", titles[most_overdue_position]);
    printf("Overdue Days: %d\n", fine_days[most_overdue_position]);

    /* Session 10 Menu loop for Tasks 2, 3, and 4 */
    do {
        printf("\n========== LIBRARY REGISTER ==========\n\n");
        printf("1. Search and Issue Book\n");
        printf("2. Return Book\n");
        printf("3. Print Library Register\n");
        printf("4. Exit\n\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            choice = 0;
        }

        switch (choice) {
            case 1:
                printf("Enter book title: ");
                scanf("%29s", search_title);

                found = 0;
                for (i = 0; i < 8; i++) {
                    if (strcmp(titles[i], search_title) == 0) {
                        printf("Found on shelf %d\n", i + 1);
                        found = 1;

                        if (strlen(issued_to[i]) == 0) {
                            printf("Enter member name: ");
                            scanf("%29s", member_name);
                            strcpy(issued_to[i], member_name);
                            printf("Issued to %s\n", member_name);
                        } else {
                            printf("Already issued to %s\n", issued_to[i]);
                        }
                        break;
                    }
                }

                if (found == 0) {
                    printf("Not available\n");
                }
                break;

            case 2:
                printf("Enter book title to return: ");
                scanf("%29s", search_title);

                found = 0;
                for (i = 0; i < 8; i++) {
                    if (strcmp(titles[i], search_title) == 0) {
                        found = 1;

                        if (strlen(issued_to[i]) > 0) {
                            strcpy(issued_to[i], "");
                            printf("Book returned successfully\n");
                        } else {
                            printf("Book is already available\n");
                        }
                        break;
                    }
                }

                if (found == 0) {
                    printf("Not available\n");
                }

                print_register(titles, issued_to);
                break;

            case 3:
                print_register(titles, issued_to);
                break;

            case 4:
                printf("Exiting program.\n");
                break;

            default:
                printf("Try again\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

void swap_ints(int *a, int *b) {
    int temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

void find_most_overdue(int *days, int count, int *position) {
    *position = 0;

    for (int i = 1; i < count; i++) {
        if (*(days + i) > *(days + *position)) {
            *position = i;
        }
    }
}
