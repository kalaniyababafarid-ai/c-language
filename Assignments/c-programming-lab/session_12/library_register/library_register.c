#include <stdio.h>
#include <string.h>

struct Date
{
    int day;
    int month;
    int year;
};

struct Book
{
    int id;
    char title[30];
    char member[30];
    struct Date issue_date;
};

void print_book(struct Book b);
void print_register(struct Book books[], int count);
void swap_ints(int *a, int *b);
void find_most_overdue(int *days, int count, int *position);
void clear_input_buffer(void);

int main(void)
{
    const int book_count = 8;
    const int fine_per_day = 2;

    /* Task 1: Sample book structure demonstrating nested Date access */
    struct Book sample_book = {
        201,
        "Sample_Book",
        "DemoMember",
        {12, 10, 2026}
    };

    printf("========== SAMPLE BOOK DETAILS ==========\n\n");
    printf("Book ID: %d\n", sample_book.id);
    printf("Book Title: %s\n", sample_book.title);
    printf("Member: %s\n", sample_book.member);
    printf("Issued: %02d/%02d/%04d\n\n",
           sample_book.issue_date.day,
           sample_book.issue_date.month,
           sample_book.issue_date.year);

    /* Task 2: Array of eight Book structures initialized at declaration */
    struct Book books[8] = {
        {101, "Ocean_Notes", "", {0, 0, 0}},
        {102, "Silent_Galaxy", "", {0, 0, 0}},
        {103, "Hidden_Gardens", "", {0, 0, 0}},
        {104, "Moonlit_River", "", {0, 0, 0}},
        {105, "Ancient_Maps", "", {0, 0, 0}},
        {106, "Crystal_Forest", "", {0, 0, 0}},
        {107, "Golden_Horizon", "", {0, 0, 0}},
        {108, "Last_Starlight", "", {0, 0, 0}}
    };

    /* Session 10: Title lengths using strlen() */
    printf("========== BOOK TITLE LENGTHS ==========\n\n");
    for (int i = 0; i < book_count; i++)
    {
        printf("%d  %-19s Length: %zu\n",
               books[i].id,
               books[i].title,
               strlen(books[i].title));
    }
    printf("\n");

    /* Display initial library register using print_book() in a loop */
    print_register(books, book_count);

    /* Session 11: Pointer demonstrations */
    printf("========== POINTER DEMONSTRATIONS ==========\n\n");

    /* 1. Fine Days with pointer arithmetic *(p + i) */
    int fine_days[8] = {3, 8, 1, 12, 5, 7, 10, 4};
    int *p = fine_days;
    int total_overdue_days = 0;

    printf("Overdue Days: ");
    for (int i = 0; i < book_count; i++)
    {
        printf("%d ", *(p + i));
        total_overdue_days += *(p + i);
    }
    printf("\n");
    printf("Total Overdue Days: %d\n", total_overdue_days);
    printf("Total Fine: \xE2\x82\xB9%d\n\n", total_overdue_days * fine_per_day);

    /* 2. Pointer dereferencing */
    int books_issued = 5;
    int *ptr = &books_issued;

    printf("Initial books_issued: %d\n", books_issued);
    printf("Address of books_issued: %p\n", (void *)ptr);
    printf("Value via *ptr: %d\n", *ptr);
    *ptr = 6;
    printf("Updated books_issued via *ptr = 6: %d\n\n", books_issued);

    /* 3. Swap first and last elements of fine_days */
    printf("Before swap - First: %d, Last: %d\n", fine_days[0], fine_days[book_count - 1]);
    swap_ints(&fine_days[0], &fine_days[book_count - 1]);
    printf("After swap  - First: %d, Last: %d\n\n", fine_days[0], fine_days[book_count - 1]);

    /* 4. Find most overdue book using the Book structure array */
    int most_overdue_position = 0;
    find_most_overdue(fine_days, book_count, &most_overdue_position);
    printf("Most Overdue Book:\n");
    printf("Book Title: %s\n", books[most_overdue_position].title);
    printf("Overdue Days: %d\n\n", fine_days[most_overdue_position]);

    /* Simple menu to test all Session 10 and Session 12 features */
    int choice = 0;
    do
    {
        printf("========== LIBRARY REGISTER ==========\n\n");
        printf("1. Search Book by Title\n");
        printf("2. Issue Book by ID\n");
        printf("3. Return Book by ID\n");
        printf("4. Print Library Register\n");
        printf("5. Exit\n\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            clear_input_buffer();
            printf("\nTry again\n\n");
            continue;
        }

        printf("\n");

        switch (choice)
        {
            case 1:
            {
                char search_title[30];
                int found = 0;

                printf("Enter book title: ");
                if (scanf("%29s", search_title) != 1)
                {
                    clear_input_buffer();
                    printf("Try again\n\n");
                    break;
                }

                for (int i = 0; i < book_count; i++)
                {
                    if (strcmp(books[i].title, search_title) == 0)
                    {
                        printf("Book found (Title length: %zu):\n", strlen(books[i].title));
                        printf("%-6s %-19s %-19s %s\n\n", "ID", "TITLE", "STATUS", "ISSUE DATE");
                        print_book(books[i]);
                        found = 1;
                        break;
                    }
                }

                if (!found)
                {
                    printf("No such book\n");
                }
                printf("\n");
                break;
            }

            case 2:
            {
                int book_id = 0;
                int found = 0;

                printf("Book ID: ");
                if (scanf("%d", &book_id) != 1)
                {
                    clear_input_buffer();
                    printf("Try again\n\n");
                    break;
                }

                for (int i = 0; i < book_count; i++)
                {
                    if (books[i].id == book_id)
                    {
                        found = 1;
                        if (strlen(books[i].member) == 0)
                        {
                            char member_name[30];
                            int day = 0;
                            int month = 0;
                            int year = 0;

                            printf("Member Name: ");
                            if (scanf("%29s", member_name) != 1)
                            {
                                clear_input_buffer();
                                printf("Try again\n");
                                break;
                            }

                            printf("Issue Date: ");
                            if (scanf("%d %d %d", &day, &month, &year) != 3)
                            {
                                clear_input_buffer();
                                printf("Try again\n");
                                break;
                            }

                            strcpy(books[i].member, member_name);
                            books[i].issue_date.day = day;
                            books[i].issue_date.month = month;
                            books[i].issue_date.year = year;

                            printf("Issued: %d, %s, %02d/%02d/%04d\n",
                                   books[i].id,
                                   books[i].member,
                                   books[i].issue_date.day,
                                   books[i].issue_date.month,
                                   books[i].issue_date.year);
                        }
                        else
                        {
                            printf("Book %d is already issued to %s.\n",
                                   books[i].id,
                                   books[i].member);
                        }
                        break;
                    }
                }

                if (!found)
                {
                    printf("No such book\n");
                }
                printf("\n");
                break;
            }

            case 3:
            {
                int book_id = 0;
                int found = 0;

                printf("Book ID: ");
                if (scanf("%d", &book_id) != 1)
                {
                    clear_input_buffer();
                    printf("Try again\n\n");
                    break;
                }

                for (int i = 0; i < book_count; i++)
                {
                    if (books[i].id == book_id)
                    {
                        found = 1;
                        if (strlen(books[i].member) > 0)
                        {
                            strcpy(books[i].member, "");

                            books[i].issue_date.day = 0;
                            books[i].issue_date.month = 0;
                            books[i].issue_date.year = 0;

                            printf("Returned: Book %d is now Available.\n\n", books[i].id);
                            print_register(books, book_count);
                        }
                        else
                        {
                            printf("Book %d is already Available.\n\n", books[i].id);
                        }
                        break;
                    }
                }

                if (!found)
                {
                    printf("No such book\n\n");
                }
                break;
            }

            case 4:
                print_register(books, book_count);
                break;

            case 5:
                printf("Exiting Library Register.\n");
                break;

            default:
                printf("Try again\n\n");
                break;
        }
    } while (choice != 5);

    return 0;
}

void print_book(struct Book b)
{
    if (strlen(b.member) == 0)
    {
        printf("%-6d %-19s %-19s %d/%d/%d\n",
               b.id,
               b.title,
               "Available",
               b.issue_date.day,
               b.issue_date.month,
               b.issue_date.year);
    }
    else
    {
        printf("%-6d %-19s %-19s %02d/%02d/%04d\n",
               b.id,
               b.title,
               b.member,
               b.issue_date.day,
               b.issue_date.month,
               b.issue_date.year);
    }
}

void print_register(struct Book books[], int count)
{
    printf("========== LIBRARY REGISTER ==========\n\n");
    printf("%-6s %-19s %-19s %s\n\n", "ID", "TITLE", "STATUS", "ISSUE DATE");

    for (int i = 0; i < count; i++)
    {
        print_book(books[i]);
    }
    printf("\n");
}

void swap_ints(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void find_most_overdue(int *days, int count, int *position)
{
    int max_index = 0;

    for (int i = 1; i < count; i++)
    {
        if (*(days + i) > *(days + max_index))
        {
            max_index = i;
        }
    }

    *position = max_index;
}

void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}
