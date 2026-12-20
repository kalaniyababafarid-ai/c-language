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

void save_register(struct Book books[], int count);
void load_register(struct Book books[], int count);
void log_action(const char *action, int book_id, struct Date date);
void print_book(struct Book b);
void show_register(struct Book books[], int count);
void issue_book(struct Book books[], int count);
void return_book(struct Book books[], int count);
int find_book_index(struct Book books[], int count, int book_id);
void clear_input_buffer(void);

int main(void)
{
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

    int choice = 0;

    load_register(books, 8);

    do
    {
        printf("\n========== LIBRARY REGISTER ==========\n\n");
        printf("1. Issue Book\n");
        printf("2. Return Book\n");
        printf("3. Show Register\n");
        printf("4. Exit\n\n");
        printf("Enter your choice: ");

        int choice_status = scanf("%d", &choice);
        if (choice_status == EOF)
        {
            printf("\nInput ended. Saving register before exit.\n");
            save_register(books, 8);
            break;
        }
        if (choice_status != 1)
        {
            clear_input_buffer();
            choice = 0;
        }

        switch (choice)
        {
            case 1:
                issue_book(books, 8);
                break;
            case 2:
                return_book(books, 8);
                break;
            case 3:
                show_register(books, 8);
                break;
            case 4:
                save_register(books, 8);
                printf("Exiting Library Register.\n");
                break;
            default:
                printf("Try again\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

void save_register(struct Book books[], int count)
{
    FILE *fp = fopen("library.txt", "w");
    if (fp == NULL)
    {
        printf("Error: Could not open library.txt for saving.\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        const char *member_out = (strlen(books[i].member) == 0) ? "-" : books[i].member;
        fprintf(fp, "%d %s %s %d %d %d\n",
                books[i].id,
                books[i].title,
                member_out,
                books[i].issue_date.day,
                books[i].issue_date.month,
                books[i].issue_date.year);
    }

    fclose(fp);
    printf("Register saved to library.txt.\n");
}

void load_register(struct Book books[], int count)
{
    FILE *fp = fopen("library.txt", "r");
    if (fp == NULL)
    {
        printf("Info: library.txt not found. Using default books.\n");
        return;
    }

    int i = 0;
    struct Book temp;

    while (i < count &&
           fscanf(fp, "%d %29s %29s %d %d %d",
                  &temp.id,
                  temp.title,
                  temp.member,
                  &temp.issue_date.day,
                  &temp.issue_date.month,
                  &temp.issue_date.year) == 6)
    {
        books[i] = temp;
        if (strcmp(books[i].member, "-") == 0)
        {
            strcpy(books[i].member, "");
        }
        i++;
    }

    fclose(fp);
    printf("Loaded %d book record(s) from library.txt.\n", i);
}

void log_action(const char *action, int book_id, struct Date date)
{
    FILE *fp = fopen("library_log.txt", "a");
    if (fp == NULL)
    {
        printf("Error: Could not open library_log.txt for logging.\n");
        return;
    }

    fprintf(fp, "%s %d %02d/%02d/%04d\n",
            action,
            book_id,
            date.day,
            date.month,
            date.year);

    fclose(fp);
}

void print_book(struct Book b)
{
    if (strlen(b.member) == 0)
    {
        printf("ID: %d | Title: %-15s | Member: Available | Issue Date: 0/0/0\n",
               b.id, b.title);
    }
    else
    {
        printf("ID: %d | Title: %-15s | Member: %-9s | Issue Date: %02d/%02d/%04d\n",
               b.id, b.title, b.member,
               b.issue_date.day, b.issue_date.month, b.issue_date.year);
    }
}

void show_register(struct Book books[], int count)
{
    printf("\n---------- Current Library Register ----------\n");
    for (int i = 0; i < count; i++)
    {
        print_book(books[i]);
    }
    printf("----------------------------------------------\n");
}

int find_book_index(struct Book books[], int count, int book_id)
{
    for (int i = 0; i < count; i++)
    {
        if (books[i].id == book_id)
        {
            return i;
        }
    }
    return -1;
}

void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

void issue_book(struct Book books[], int count)
{
    int book_id;
    char member_name[30];
    struct Date issue_date;

    printf("Enter book ID to issue: ");
    if (scanf("%d", &book_id) != 1)
    {
        clear_input_buffer();
        printf("Invalid book ID.\n");
        return;
    }

    int index = find_book_index(books, count, book_id);
    if (index == -1)
    {
        printf("No such book\n");
        return;
    }

    if (strlen(books[index].member) > 0)
    {
        printf("Book %d is already issued to %s.\n", book_id, books[index].member);
        return;
    }

    printf("Enter member name: ");
    if (scanf("%29s", member_name) != 1 || strcmp(member_name, "-") == 0)
    {
        clear_input_buffer();
        printf("Invalid member name.\n");
        return;
    }

    printf("Enter issue date (day month year): ");
    if (scanf("%d %d %d", &issue_date.day, &issue_date.month, &issue_date.year) != 3 ||
        issue_date.day < 1 || issue_date.day > 31 ||
        issue_date.month < 1 || issue_date.month > 12 ||
        issue_date.year < 1)
    {
        clear_input_buffer();
        printf("Invalid date.\n");
        return;
    }

    strcpy(books[index].member, member_name);
    books[index].issue_date = issue_date;

    log_action("ISSUED", book_id, issue_date);
    printf("Book %d issued to %s on %02d/%02d/%04d.\n",
           book_id,
           books[index].member,
           issue_date.day,
           issue_date.month,
           issue_date.year);
}

void return_book(struct Book books[], int count)
{
    int book_id;
    struct Date return_date;

    printf("Enter book ID to return: ");
    if (scanf("%d", &book_id) != 1)
    {
        clear_input_buffer();
        printf("Invalid book ID.\n");
        return;
    }

    int index = find_book_index(books, count, book_id);
    if (index == -1)
    {
        printf("No such book\n");
        return;
    }

    if (strlen(books[index].member) == 0)
    {
        printf("Book %d is not currently issued.\n", book_id);
        return;
    }

    printf("Enter return date (day month year): ");
    if (scanf("%d %d %d", &return_date.day, &return_date.month, &return_date.year) != 3 ||
        return_date.day < 1 || return_date.day > 31 ||
        return_date.month < 1 || return_date.month > 12 ||
        return_date.year < 1)
    {
        clear_input_buffer();
        printf("Invalid date.\n");
        return;
    }

    log_action("RETURNED", book_id, return_date);

    strcpy(books[index].member, "");
    books[index].issue_date.day = 0;
    books[index].issue_date.month = 0;
    books[index].issue_date.year = 0;

    printf("Book %d returned successfully on %02d/%02d/%04d.\n",
           book_id,
           return_date.day,
           return_date.month,
           return_date.year);
}
