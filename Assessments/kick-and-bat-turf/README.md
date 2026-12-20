# Kick & Bat Turf — Complete Booking System & Website (M3-A1)

**Live Website (GitHub Pages):** `[REPLACE_WITH_YOUR_GITHUB_PAGES_LINK]`  
*(Example: `https://<your-username>.github.io/kick-and-bat-turf/`)*

![Kick & Bat Turf Website Screenshot](screenshot.png)

---

## Project Overview

- **Project Name:** Kick & Bat Turf
- **Assessment:** TOPS Technologies — Software Engineering Case Study **M3-A1**
- **Client:** Mr. Harshad Desai
- **Location:** Bopal, Ahmedabad

### Client Problem

Mr. Harshad Desai runs **Kick & Bat Turf**, a box-cricket turf in Bopal, Ahmedabad booked by the hour from **12:00 PM to 12:00 AM**. Previously, bookings were recorded manually on a whiteboard, causing three core problems:

1. Teams were accidentally **double-booked** for the same slot.
2. Staff forgot to apply the **weekend surcharge** (+ Rs. 200/hour on Saturday and Sunday) or calculate mixed off-peak/peak hours correctly.
3. There was no quick way to know the day's **total hours booked, occupancy percentage, or cash collection**.

### Project Objectives

1. **Plan (M1):** Produce a Kanban board with user stories and a new-booking flowchart with decision diamonds.
2. **Website (M2):** Build a single-page responsive Bootstrap 5 website that Mr. Desai can share with new players to view rates, timings, and submit a booking request.
3. **C Booking Program (M3):** Deliver a validated, warning-free C console program with a weekly slot board, conflict-free booking engine, accurate per-hour pricing, cancellation with fee/refund, search, day reports, and persistent text-file storage.

---

## Technologies Used

- **C Programming (GCC, `-Wall -Wextra -std=c11`)** — Standard C library only (`<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<ctype.h>`)
- **HTML5** — Semantic layout with native HTML5 form validation attributes only
- **CSS3** — Custom responsive stylesheet (`style.css`)
- **Bootstrap 5.3** — Responsive grid, navbar, cards, tables, and form controls
- **Text-File Storage** — `program/bookings.txt` for persistent bookings and ID tracking

---

## Folder Structure

```text
kick-and-bat-turf/
├── index.html                  # Responsive Bootstrap 5 player website
├── style.css                   # Custom CSS theme and responsive rules
├── README.md                   # Project documentation (this file)
├── screenshot.png              # Desktop website screenshot
├── program/
│   ├── turf.c                  # Complete C booking management program
│   └── bookings.txt            # Persistent booking storage file (starts empty)
└── planning/
    ├── kanban-board.png        # Kanban board with 9 user stories (R1)
    └── booking-flowchart.png   # New booking flowchart with 6 decision diamonds (R1)
```

---

## Planning Diagrams (M1 — R1)

### Kanban Board
Contains 9 user stories following `As a ... I want ... so that ...` across **To Do**, **In Progress**, and **Done** columns covering requirements R1–R9.

![Kanban Board](planning/kanban-board.png)

### New Booking Flowchart
Illustrates the complete **New Booking** workflow with **6 labelled decision diamonds** covering input validation, midnight boundary check, slot availability, off-peak/peak pricing, weekend surcharge, and the 3-hour 10% discount.

![Booking Flowchart](planning/booking-flowchart.png)

---

## Website Features (M2 — R8 & R9)

1. **Responsive Navigation Bar** — Collapses cleanly on mobile and links to every section.
2. **Hero Section** — Highlights Kick & Bat Turf, Bopal location, noon-to-midnight hours, quick stats, and call-to-action buttons.
3. **About Section** — Explains the client's turf and its three core guarantees.
4. **Three Pricing Cards** — `OFF-PEAK` (Rs. 800/hour), `PEAK` (Rs. 1,200/hour), and `WEEKEND` (+ Rs. 200/hour on Saturday and Sunday), plus a banner highlighting the **10% discount for 3-hour bookings**.
5. **Timings Table** — Responsive table listing all 12 hourly slots (Slot 1: 12–1 PM through Slot 12: 11 PM–12 AM) with weekday and weekend rates.
6. **Booking Request Form** — Team name, 10-digit phone number, date, start time, and hours (1–3) validated strictly with **HTML5 attributes only** (`required`, `minlength`, `maxlength`, `pattern="[0-9]{10}"`, `min`, `max`, `type="tel"`, `type="date"`, `type="number"`). No JavaScript validation is used.
7. **Contact Footer** — Displays the turf name, manager, Bopal, Ahmedabad location, and operating hours (no invented phone number or email address).
8. **Responsive Layout** — Verified at **360px** (mobile), **768px** (tablet), and **1200px** (desktop) with no horizontal overflow; pricing cards stack vertically on mobile.

---

## C Booking Program Features (M3 — R2 to R7)

The menu displays **exactly six options** and repeats until option `6` is chosen:

1. **Week board** — Monday–Sunday across all 12 slots (`--` for available, booking ID for occupied).
2. **New booking** — Reads day (1–7), start slot (1–12), hours (1–3), team name, and 10-digit phone number. Rejects bookings extending past midnight or overlapping occupied slots without consuming an ID. Prints a full receipt with hourly breakdown, total, discount, and final payable amount (2 decimal places).
3. **Cancel booking** — Cancels an active booking by ID, frees its slots, preserves the record as cancelled, and prints the **20% cancellation fee** and **80% refund** (2 decimal places). Blocks cancelling already-cancelled or nonexistent IDs.
4. **Search booking** — Searches active bookings by team name (case-insensitive) or 10-digit phone number. Shows ID, name, day, slots, and payable amount, or prints `No booking found.`
5. **Day report** — Shows all active bookings for a chosen day in ascending slot order, followed by booked hours out of 12, occupancy percentage (1 decimal place), and total collection (2 decimal places). Empty days display `0 of 12 hours`, `0.0% occupancy`, and `Rs. 0.00 collection`.
6. **Save & Exit** — Writes all bookings (active and cancelled) and the next booking ID to `bookings.txt` and exits cleanly.

### Clean Code & Validation (R7)

- One separate function for each menu option (`showWeekBoard`, `newBooking`, `cancelBooking`, `searchBooking`, `dayReport`, `saveBookings`).
- Pricing rates and rules defined with `#define` constants.
- Strict line-based input validation using `fgets` and `strtol` prevents invalid input crashes and infinite loops.
- Phone numbers are read and stored as strings and accepted only when `strlen(phone) == 10` and every character is `'0'`–`'9'`.
- Compiles cleanly with zero warnings under `gcc -Wall -Wextra -std=c11`.

---

## Pricing Rules

| Rule | Detail |
| :--- | :--- |
| **Operating Days** | Day 1 = Monday ... Day 7 = Sunday |
| **Slots** | Slot 1 (12–1 PM) ... Slot 6 (5–6 PM) ... Slot 7 (6–7 PM) ... Slot 12 (11 PM–12 AM) |
| **Off-Peak Rate** | Slots 1–6: **Rs. 800.00 / hour** |
| **Peak Rate** | Slots 7–12: **Rs. 1,200.00 / hour** |
| **Weekend Surcharge** | Saturday (Day 6) & Sunday (Day 7): **+ Rs. 200.00 / hour** |
| **Booking Length** | 1–3 consecutive hours, ending by midnight |
| **3-Hour Discount** | **10% off** total amount for exactly 3 hours |
| **Cancellation Policy** | **20% fee** retained, **80% refunded** |
| **Booking IDs** | Unique, starting from **101** (rejected bookings never consume an ID) |

Each hour is priced individually so bookings crossing from Slot 6 to Slot 7 are billed accurately.

---

## How to Compile and Run the C Program

Open a terminal inside the `program/` folder:

```bash
cd program
gcc -Wall -Wextra -std=c11 turf.c -o turf
```

Run the compiled program:

- **Windows (Command Prompt / PowerShell):**
  ```powershell
  .\turf.exe
  ```
- **Linux / macOS / Git Bash:**
  ```bash
  ./turf
  ```

> **Note:** Always run the executable from inside `program/` so it reads and writes `program/bookings.txt` correctly.

---

## How Data Storage Works (`program/bookings.txt`)

- On startup, the program reads `bookings.txt`. If the file is missing or empty, it starts safely with an empty week and next booking ID `101`.
- The first line stores the next booking ID counter (`NEXT_ID|<id>`).
- Each subsequent line stores one booking record separated by `|`:
  ```text
  id|day|startSlot|hours|teamName|phone|totalAmount|discount|payable|active
  ```
  where `active` is `1` (active) or `0` (cancelled).
- On startup, the weekly board is rebuilt strictly from active records, while cancelled records are preserved.
- On choosing menu option `6` (`Save & Exit`), all records and the next booking ID are written back to `bookings.txt`.

---

## Mandatory Test Cases (T1–T10)

Executed sequentially starting from an empty week (`bookings.txt` removed before T1):

| Test | Action & Input | Expected Result | Actual Status |
| :--- | :--- | :--- | :--- |
| **T1** | New booking: Day 2, Slot 3, 1 hr, `Ravi`, `9876543210` | ID `101`, Rs. `800.00` | PASS |
| **T2** | New booking: Day 3, Slot 6, 2 hrs, `Sneha`, `9123456780` | ID `102`, Slot 6 (800) + Slot 7 (1,200) = Rs. `2000.00` | PASS |
| **T3** | New booking: Day 6, Slot 10, 3 hrs, `Meet`, `9876501234` | ID `103`, 3 × 1,400 = 4,200 − 10% (420) = Rs. `3780.00` | PASS |
| **T4** | New booking: Day 7, Slot 11, 2 hrs, `Arjun`, `9988776655` | ID `104`, 2 × 1,400 = Rs. `2800.00` | PASS |
| **T5** | New booking: Day 7, Slot 12, 2 hrs, `Kunal`, `9090909090` | Rejected (extends beyond midnight); no ID used | PASS |
| **T6** | New booking: Day 6, Slot 11, 1 hr, `Kunal`, `9090909090` | Rejected (Saturday slot 11 booked by `103`); no ID used | PASS |
| **T7** | Cancel booking ID `102` | Fee Rs. `400.00`, Refund Rs. `1600.00`; Wed slots 6–7 show `--` | PASS |
| **T8** | Day report: Day 6 | Only `103`, `3 of 12 hours`, `25.0% occupancy`, `Rs. 3780.00 collection` | PASS |
| **T9** | Search booking: `9876501234` | Shows `103`: `Meet`, `Saturday`, `Slots 10-12`, `Rs. 3780.00` | PASS |
| **T10** | Save & Exit, restart program | Board keeps `101`, `103`, `104`; `102` stays cancelled; next booking gets ID `105` | PASS |

After completing verification, `program/bookings.txt` was restored to an empty file so the project starts cleanly.

---

## Opening the Website Locally

Simply open `index.html` in any modern web browser (Chrome, Edge, Firefox, or Safari). To preview after deploying to GitHub Pages, replace `[REPLACE_WITH_YOUR_GITHUB_PAGES_LINK]` at the top of this README with your live URL.
