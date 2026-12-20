#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Turf dimensions and limits */
#define NUM_DAYS 7
#define NUM_SLOTS 12
#define MIN_HOURS 1
#define MAX_HOURS 3
#define MAX_BOOKINGS 500
#define MAX_NAME_LEN 64
#define PHONE_LEN 10
#define INPUT_BUF_SIZE 128

/* Business rules and pricing rates */
#define FIRST_BOOKING_ID 101
#define OFF_PEAK_LAST_SLOT 6
#define OFF_PEAK_RATE 800.0
#define PEAK_RATE 1200.0
#define WEEKEND_SURCHARGE 200.0
#define DISCOUNT_HOURS 3
#define DISCOUNT_RATE 0.10
#define CANCEL_FEE_RATE 0.20
#define REFUND_RATE 0.80

/* Data storage file */
#define DATA_FILE "bookings.txt"

typedef struct {
    int id;
    int day;                        /* 1 = Monday ... 7 = Sunday */
    int startSlot;                  /* 1 ... 12 */
    int hours;                      /* 1 ... 3 */
    char teamName[MAX_NAME_LEN];
    char phone[PHONE_LEN + 1];      /* 10 digits + null terminator */
    double hourlyPrices[MAX_HOURS];
    double totalAmount;
    double discount;
    double payable;
    int active;                     /* 1 = active, 0 = cancelled */
} Booking;

/* Global state */
static Booking bookings[MAX_BOOKINGS];
static int bookingCount = 0;
static int nextBookingId = FIRST_BOOKING_ID;
static int weekBoard[NUM_DAYS][NUM_SLOTS]; /* 0 = free, >0 = booking ID */

static const char *DAY_NAMES[NUM_DAYS] = {
    "Monday", "Tuesday", "Wednesday", "Thursday",
    "Friday", "Saturday", "Sunday"
};

static const char *DAY_SHORT[NUM_DAYS] = {
    "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"
};

static const char *SLOT_TIMES[NUM_SLOTS] = {
    "12-1 PM", "1-2 PM", "2-3 PM", "3-4 PM",
    "4-5 PM", "5-6 PM", "6-7 PM", "7-8 PM",
    "8-9 PM", "9-10 PM", "10-11 PM", "11 PM-12 AM"
};

/* ---------- Helper utilities ---------- */

static void trimWhitespace(char *s) {
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
    size_t start = 0;
    while (s[start] != '\0' && isspace((unsigned char)s[start])) {
        start++;
    }
    if (start > 0) {
        memmove(s, s + start, strlen(s + start) + 1);
    }
}

static int readLine(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0; /* EOF or read error */
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else if (len == size - 1) {
        /* Discard remaining characters on oversized line */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* flush */
        }
    }
    trimWhitespace(buf);
    return 1;
}

static int parseStrictInt(const char *s, int *outVal) {
    if (s[0] == '\0') {
        return 0;
    }
    char *endPtr = NULL;
    long val = strtol(s, &endPtr, 10);
    if (*endPtr != '\0') {
        return 0;
    }
    if (val < -2147483647L || val > 2147483647L) {
        return 0;
    }
    *outVal = (int)val;
    return 1;
}

static int readIntInRange(const char *prompt, int minVal, int maxVal,
                          const char *errMsg, int *outVal) {
    char buf[INPUT_BUF_SIZE];
    int value = 0;

    for (;;) {
        printf("%s", prompt);
        if (!readLine(buf, sizeof(buf))) {
            return 0;
        }
        if (parseStrictInt(buf, &value) && value >= minVal && value <= maxVal) {
            *outVal = value;
            return 1;
        }
        printf("%s\n", errMsg);
    }
}

static int readTeamName(const char *prompt, char *outName, size_t outSize) {
    char buf[INPUT_BUF_SIZE];

    for (;;) {
        printf("%s", prompt);
        if (!readLine(buf, sizeof(buf))) {
            return 0;
        }
        if (buf[0] == '\0') {
            printf("Team name cannot be empty. Please try again.\n");
            continue;
        }
        if (strchr(buf, '|') != NULL) {
            printf("Team name cannot contain the '|' character. Please try again.\n");
            continue;
        }
        if (strlen(buf) >= outSize) {
            printf("Team name is too long (maximum %zu characters).\n", outSize - 1);
            continue;
        }
        strcpy(outName, buf);
        return 1;
    }
}

static int isValidPhone(const char *phone) {
    if (strlen(phone) != PHONE_LEN) {
        return 0;
    }
    for (int i = 0; i < PHONE_LEN; i++) {
        if (phone[i] < '0' || phone[i] > '9') {
            return 0;
        }
    }
    return 1;
}

static int readPhone(const char *prompt, char *outPhone) {
    char buf[INPUT_BUF_SIZE];

    for (;;) {
        printf("%s", prompt);
        if (!readLine(buf, sizeof(buf))) {
            return 0;
        }
        if (isValidPhone(buf)) {
            strcpy(outPhone, buf);
            return 1;
        }
        printf("Phone number must be exactly 10 digits (0-9 only).\n");
    }
}

static int equalsIgnoreCase(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static double calculateHourPrice(int day, int slot) {
    double rate = (slot <= OFF_PEAK_LAST_SLOT) ? OFF_PEAK_RATE : PEAK_RATE;
    if (day == 6 || day == 7) {
        rate += WEEKEND_SURCHARGE;
    }
    return rate;
}

static void formatSlotRange(int startSlot, int hours, char *outBuf, size_t outSize) {
    int endSlot = startSlot + hours - 1;
    if (hours == 1) {
        snprintf(outBuf, outSize, "Slot %d (%s)", startSlot, SLOT_TIMES[startSlot - 1]);
    } else {
        snprintf(outBuf, outSize, "Slots %d-%d", startSlot, endSlot);
    }
}

static void clearBoard(void) {
    for (int d = 0; d < NUM_DAYS; d++) {
        for (int s = 0; s < NUM_SLOTS; s++) {
            weekBoard[d][s] = 0;
        }
    }
}

static void rebuildBoard(void) {
    clearBoard();
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].active == 1) {
            int d = bookings[i].day - 1;
            int start = bookings[i].startSlot - 1;
            for (int h = 0; h < bookings[i].hours; h++) {
                if (d >= 0 && d < NUM_DAYS && start + h >= 0 && start + h < NUM_SLOTS) {
                    weekBoard[d][start + h] = bookings[i].id;
                }
            }
        }
    }
}

static void loadBookings(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    bookingCount = 0;
    nextBookingId = FIRST_BOOKING_ID;
    clearBoard();

    if (fp == NULL) {
        /* File does not exist yet: start with an empty week */
        return;
    }

    char line[256];
    int lineNo = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        trimWhitespace(line);
        if (line[0] == '\0') {
            continue;
        }
        lineNo++;

        /* First non-empty line stores NEXT_ID|<id> */
        if (lineNo == 1 && strncmp(line, "NEXT_ID|", 8) == 0) {
            int savedNext = 0;
            if (parseStrictInt(line + 8, &savedNext) && savedNext >= FIRST_BOOKING_ID) {
                nextBookingId = savedNext;
            }
            continue;
        }

        if (bookingCount >= MAX_BOOKINGS) {
            break;
        }

        Booking b;
        memset(&b, 0, sizeof(b));

        int parsed = sscanf(
            line,
            "%d|%d|%d|%d|%63[^|]|%10[^|]|%lf|%lf|%lf|%d",
            &b.id,
            &b.day,
            &b.startSlot,
            &b.hours,
            b.teamName,
            b.phone,
            &b.totalAmount,
            &b.discount,
            &b.payable,
            &b.active
        );

        if (parsed != 10) {
            continue;
        }

        /* Validate loaded record bounds before accepting */
        if (b.id < FIRST_BOOKING_ID ||
            b.day < 1 || b.day > NUM_DAYS ||
            b.startSlot < 1 || b.startSlot > NUM_SLOTS ||
            b.hours < MIN_HOURS || b.hours > MAX_HOURS ||
            b.startSlot + b.hours - 1 > NUM_SLOTS ||
            !isValidPhone(b.phone) ||
            (b.active != 0 && b.active != 1)) {
            continue;
        }

        for (int h = 0; h < b.hours; h++) {
            b.hourlyPrices[h] = calculateHourPrice(b.day, b.startSlot + h);
        }

        bookings[bookingCount++] = b;
        if (b.id >= nextBookingId) {
            nextBookingId = b.id + 1;
        }
    }

    fclose(fp);
    rebuildBoard();
}

static void printMenu(void) {
    printf("\n========================================\n");
    printf("        KICK & BAT TURF - BOOKING       \n");
    printf("           Bopal, Ahmedabad             \n");
    printf("========================================\n");
    printf("1. Week board\n");
    printf("2. New booking\n");
    printf("3. Cancel booking\n");
    printf("4. Search booking\n");
    printf("5. Day report\n");
    printf("6. Save & Exit\n");
    printf("----------------------------------------\n");
}

static void printReceipt(const Booking *b) {
    char slotDesc[40];
    formatSlotRange(b->startSlot, b->hours, slotDesc, sizeof(slotDesc));

    printf("\n----------- BOOKING RECEIPT ------------\n");
    printf("Booking ID   : %d\n", b->id);
    printf("Team Name    : %s\n", b->teamName);
    printf("Phone        : %s\n", b->phone);
    printf("Day          : %s (Day %d)\n", DAY_NAMES[b->day - 1], b->day);
    printf("Booked Slots : %s\n", slotDesc);
    printf("Duration     : %d hour(s)\n", b->hours);
    printf("Hourly Rates :\n");
    for (int h = 0; h < b->hours; h++) {
        int slotNum = b->startSlot + h;
        const char *period = (slotNum <= OFF_PEAK_LAST_SLOT) ? "Off-Peak" : "Peak";
        printf("  Slot %2d (%-11s) %-8s : Rs. %.2f\n",
               slotNum, SLOT_TIMES[slotNum - 1], period, b->hourlyPrices[h]);
    }
    if (b->day == 6 || b->day == 7) {
        printf("  (Includes weekend surcharge of Rs. %.2f/hour)\n", WEEKEND_SURCHARGE);
    }
    printf("----------------------------------------\n");
    printf("Total Amount : Rs. %.2f\n", b->totalAmount);
    printf("Discount     : Rs. %.2f%s\n",
           b->discount, (b->hours == DISCOUNT_HOURS) ? " (10% for 3 hours)" : "");
    printf("Payable      : Rs. %.2f\n", b->payable);
    printf("----------------------------------------\n");
    printf("Booking %d saved successfully.\n", b->id);
}

/* ---------- Menu Option 1: Week Board ---------- */

static void showWeekBoard(void) {
    printf("\n============================= WEEKLY SLOT BOARD =============================\n");
    printf("Slot | Timing      |");
    for (int d = 0; d < NUM_DAYS; d++) {
        printf(" %-4s |", DAY_SHORT[d]);
    }
    printf("\n-----+-------------+");
    for (int d = 0; d < NUM_DAYS; d++) {
        printf("------+");
    }
    printf("\n");

    for (int s = 0; s < NUM_SLOTS; s++) {
        printf(" %2d  | %-11s |", s + 1, SLOT_TIMES[s]);
        for (int d = 0; d < NUM_DAYS; d++) {
            if (weekBoard[d][s] == 0) {
                printf("  --  |");
            } else {
                printf(" %-4d |", weekBoard[d][s]);
            }
        }
        printf("\n");
    }
    printf("-----------------------------------------------------------------------------\n");
    printf("Legend: -- = Available   |   Number = Booking ID   |   Day 1=Mon ... 7=Sun\n");
}

/* ---------- Menu Option 2: New Booking ---------- */

static void newBooking(void) {
    int day = 0;
    int startSlot = 0;
    int hours = 0;
    char teamName[MAX_NAME_LEN];
    char phone[PHONE_LEN + 1];

    printf("\n--- NEW BOOKING ---\n");
    printf("Days: 1=Mon, 2=Tue, 3=Wed, 4=Thu, 5=Fri, 6=Sat, 7=Sun\n");

    if (bookingCount >= MAX_BOOKINGS) {
        printf("Rejected. Maximum booking record capacity (%d) reached.\n", MAX_BOOKINGS);
        return;
    }

    if (!readIntInRange("Enter day (1-7): ", 1, NUM_DAYS,
                        "Day must be 1 to 7.", &day)) {
        return;
    }
    if (!readIntInRange("Enter starting slot (1-12): ", 1, NUM_SLOTS,
                        "Slot must be 1 to 12.", &startSlot)) {
        return;
    }
    if (!readIntInRange("Enter number of hours (1-3): ", MIN_HOURS, MAX_HOURS,
                        "Hours must be 1 to 3.", &hours)) {
        return;
    }
    if (!readTeamName("Enter team name: ", teamName, sizeof(teamName))) {
        return;
    }
    if (!readPhone("Enter 10-digit phone number: ", phone)) {
        return;
    }

    /* Check midnight boundary */
    if (startSlot + hours - 1 > NUM_SLOTS) {
        printf("\nRejected. Booking cannot extend beyond midnight.\n");
        printf("Slot %d with %d hour(s) exceeds slot 12 (11 PM-12 AM). No booking ID used.\n",
               startSlot, hours);
        return;
    }

    /* Check slot availability */
    for (int h = 0; h < hours; h++) {
        int slotNum = startSlot + h;
        int existingId = weekBoard[day - 1][slotNum - 1];
        if (existingId != 0) {
            printf("\nRejected. %s slot %d (%s) is already booked by booking %d.\n",
                   DAY_NAMES[day - 1], slotNum, SLOT_TIMES[slotNum - 1], existingId);
            printf("No booking ID used.\n");
            return;
        }
    }

    /* Build booking and calculate pricing hour-by-hour */
    Booking b;
    memset(&b, 0, sizeof(b));
    b.id = nextBookingId++;
    b.day = day;
    b.startSlot = startSlot;
    b.hours = hours;
    strcpy(b.teamName, teamName);
    strcpy(b.phone, phone);
    b.totalAmount = 0.0;

    for (int h = 0; h < hours; h++) {
        double price = calculateHourPrice(day, startSlot + h);
        b.hourlyPrices[h] = price;
        b.totalAmount += price;
    }

    if (hours == DISCOUNT_HOURS) {
        b.discount = b.totalAmount * DISCOUNT_RATE;
    } else {
        b.discount = 0.0;
    }
    b.payable = b.totalAmount - b.discount;
    b.active = 1;

    /* Store booking and mark board slots */
    bookings[bookingCount++] = b;
    for (int h = 0; h < hours; h++) {
        weekBoard[day - 1][startSlot - 1 + h] = b.id;
    }

    printReceipt(&b);
}

/* ---------- Menu Option 3: Cancel Booking ---------- */

static void cancelBooking(void) {
    char buf[INPUT_BUF_SIZE];
    int targetId = 0;

    printf("\n--- CANCEL BOOKING ---\n");
    for (;;) {
        printf("Enter booking ID to cancel: ");
        if (!readLine(buf, sizeof(buf))) {
            return;
        }
        if (parseStrictInt(buf, &targetId) && targetId >= 1) {
            break;
        }
        printf("Please enter a valid positive numeric booking ID.\n");
    }

    int foundIdx = -1;
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].id == targetId) {
            foundIdx = i;
            break;
        }
    }

    if (foundIdx == -1) {
        printf("Booking ID %d does not exist.\n", targetId);
        return;
    }

    if (bookings[foundIdx].active == 0) {
        printf("Booking ID %d is already cancelled.\n", targetId);
        return;
    }

    Booking *b = &bookings[foundIdx];
    b->active = 0;

    /* Free associated slots on week board */
    for (int h = 0; h < b->hours; h++) {
        int slotIdx = b->startSlot - 1 + h;
        if (weekBoard[b->day - 1][slotIdx] == b->id) {
            weekBoard[b->day - 1][slotIdx] = 0;
        }
    }

    double fee = b->payable * CANCEL_FEE_RATE;
    double refund = b->payable * REFUND_RATE;

    char slotDesc[40];
    formatSlotRange(b->startSlot, b->hours, slotDesc, sizeof(slotDesc));

    printf("\nBooking %d (%s, %s, %s) has been cancelled.\n",
           b->id, b->teamName, DAY_NAMES[b->day - 1], slotDesc);
    printf("Payable Amount   : Rs. %.2f\n", b->payable);
    printf("Cancellation Fee : Rs. %.2f (20%%)\n", fee);
    printf("Refund Amount    : Rs. %.2f (80%%)\n", refund);
    printf("Associated slots are now available.\n");
}

/* ---------- Menu Option 4: Search Booking ---------- */

static void searchBooking(void) {
    char query[INPUT_BUF_SIZE];

    printf("\n--- SEARCH BOOKING ---\n");
    for (;;) {
        printf("Enter team name or 10-digit phone number: ");
        if (!readLine(query, sizeof(query))) {
            return;
        }
        if (query[0] != '\0') {
            break;
        }
        printf("Search query cannot be empty. Please try again.\n");
    }

    int matches = 0;
    for (int i = 0; i < bookingCount; i++) {
        const Booking *b = &bookings[i];
        if (b->active != 1) {
            continue;
        }
        if (equalsIgnoreCase(b->teamName, query) || strcmp(b->phone, query) == 0) {
            char slotDesc[40];
            formatSlotRange(b->startSlot, b->hours, slotDesc, sizeof(slotDesc));
            if (matches == 0) {
                printf("\nMatching active booking(s):\n");
                printf("------------------------------------------------------------\n");
            }
            printf("ID: %d | Team: %s | Day: %s | %s | Payable: Rs. %.2f\n",
                   b->id, b->teamName, DAY_NAMES[b->day - 1], slotDesc, b->payable);
            matches++;
        }
    }

    if (matches == 0) {
        printf("No booking found.\n");
    } else {
        printf("------------------------------------------------------------\n");
    }
}

/* ---------- Menu Option 5: Day Report ---------- */

static void dayReport(void) {
    int day = 0;

    printf("\n--- DAY REPORT ---\n");
    if (!readIntInRange("Select day (1=Mon ... 7=Sun): ", 1, NUM_DAYS,
                        "Day must be 1 to 7.", &day)) {
        return;
    }

    /* Collect active bookings for the selected day */
    int indices[NUM_SLOTS];
    int count = 0;
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].active == 1 && bookings[i].day == day) {
            if (count < NUM_SLOTS) {
                indices[count++] = i;
            }
        }
    }

    /* Sort by starting slot ascending */
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (bookings[indices[j]].startSlot < bookings[indices[i]].startSlot) {
                int tmp = indices[i];
                indices[i] = indices[j];
                indices[j] = tmp;
            }
        }
    }

    int bookedHours = 0;
    double totalCollection = 0.0;

    printf("\n=== DAY REPORT: %s (Day %d) ===\n", DAY_NAMES[day - 1], day);
    if (count == 0) {
        printf("No active bookings for this day.\n");
    } else {
        printf("ID   | Team Name          | Slots        | Payable\n");
        printf("-----+--------------------+--------------+------------\n");
        for (int i = 0; i < count; i++) {
            const Booking *b = &bookings[indices[i]];
            char slotDesc[24];
            if (b->hours == 1) {
                snprintf(slotDesc, sizeof(slotDesc), "Slot %d", b->startSlot);
            } else {
                snprintf(slotDesc, sizeof(slotDesc), "Slots %d-%d",
                         b->startSlot, b->startSlot + b->hours - 1);
            }
            printf("%-4d | %-18s | %-12s | Rs. %.2f\n",
                   b->id, b->teamName, slotDesc, b->payable);
            bookedHours += b->hours;
            totalCollection += b->payable;
        }
    }

    double occupancy = ((double)bookedHours / (double)NUM_SLOTS) * 100.0;
    printf("---------------------------------------------\n");
    printf("%d of %d hours\n", bookedHours, NUM_SLOTS);
    printf("%.1f%% occupancy\n", occupancy);
    printf("Rs. %.2f collection\n", totalCollection);
}

/* ---------- Menu Option 6: Save & Exit ---------- */

static void saveBookings(void) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("Error: Could not open %s for saving.\n", DATA_FILE);
        return;
    }

    fprintf(fp, "NEXT_ID|%d\n", nextBookingId);
    for (int i = 0; i < bookingCount; i++) {
        const Booking *b = &bookings[i];
        fprintf(fp, "%d|%d|%d|%d|%s|%s|%.2f|%.2f|%.2f|%d\n",
                b->id,
                b->day,
                b->startSlot,
                b->hours,
                b->teamName,
                b->phone,
                b->totalAmount,
                b->discount,
                b->payable,
                b->active);
    }

    fclose(fp);
    printf("\nAll bookings saved to %s. Goodbye!\n", DATA_FILE);
}

/* ---------- Main Loop ---------- */

int main(void) {
    int choice = 0;

    loadBookings();

    for (;;) {
        printMenu();
        if (!readIntInRange("Enter your choice (1-6): ", 1, 6,
                            "Menu option must be 1 to 6.", &choice)) {
            printf("\nInput ended. Exiting without further changes.\n");
            break;
        }

        switch (choice) {
            case 1:
                showWeekBoard();
                break;
            case 2:
                newBooking();
                break;
            case 3:
                cancelBooking();
                break;
            case 4:
                searchBooking();
                break;
            case 5:
                dayReport();
                break;
            case 6:
                saveBookings();
                return 0;
            default:
                printf("Menu option must be 1 to 6.\n");
                break;
        }
    }

    return 0;
}
