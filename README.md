# Browser History Manager in C

A browser tab and navigation history manager implemented in C,
simulating how modern browsers handle tabs and page history.

## Data Structures Used
- **Doubly Linked Circular List with Sentinel** — manages open tabs
- **Two Stacks per Tab** — BACKWARD and FORWARD navigation history

## Features
- `NEW_TAB` — open a new tab with default page
- `CLOSE` — close current tab
- `OPEN <ID>` — switch to tab by ID
- `NEXT / PREV` — navigate between tabs
- `PAGE <ID>` — open a page in current tab
- `BACKWARD / FORWARD` — navigate page history
- `PRINT` — display all open tabs
- `PRINT_HISTORY <ID>` — display full page history of a tab

## How to Run
```bash
make
./tema1
```

Input is read from `tema1.in`, output is written to `tema1.out`.

## Project Structure
- `tema1.c` — all function implementations
- `tema1.h` — data structure definitions
- `Makefile` — build configuration

## Technical Highlights
- Manual memory management (malloc/free)
- Doubly linked circular list with sentinel node
- Stack-based navigation history
- No memory leaks (tested with Valgrind)
