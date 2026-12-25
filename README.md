# Fintracker-C-

A modular desktop personal finance tracker written in C++20 and Qt 6 Widgets with custom `QPainter` analytics charts (no extra `Qt6Charts` dependency required). The application supports multi-user authentication with custom password hashing, full transaction management, monthly budgeting, rich financial statistics, interactive charts, and CSV export for Excel.

## Features

- **User Authentication (GUI):** Sign up and log in with duplicate username validation, whitespace checks, and password confirmation.
- **Custom Password Hashing:** Passwords are hashed before being written to disk using a custom Donald Knuth multiplicative hash implementation (`src/hash_func.cpp`).
- **Transaction Management:** Add, **edit** (double-click or button), and **delete** expenses and income entries with date picker (`dd/MM/yyyy`), amount spinner, live search, and category filter.
- **Monthly Budget Tracker:** Set a per-user spending limit for the current calendar month with a color-coded progress bar (green / amber / red) saved to `<username>_budget.txt`.
- **Period Filtering & Extended Statistics:** Filter metrics and charts by `All Time`, `This Month`, `Last 30 Days`, `Last 3 Months`, or `This Year` — showing Balance, Total Income, Total Expense, Savings Rate, Top Category, Max/Min/Average/Median Expense, Max/Average Income, and largest expense details.
- **Interactive Charts (Pure `QPainter`):**
  - **Expenses by Category** — interactive donut chart with legend and hover tooltips.
  - **Income vs. Expenses by Month** — grouped bar chart across active months (up to 12) with net summary tooltips.
  - **Cumulative Balance Trend** — area/line chart ordered chronologically with zero baseline and hover tooltips.
- **Excel Export (CSV):** Export transaction history via a native Save File dialog into an Excel-compatible `.csv` spreadsheet with UTF-8 BOM and semicolon delimiter (`sep=;`).
- **Isolated User Storage:** Maintains backward-compatible local text files (`usernames.txt`, `passwords.txt`, `<username>_transactions.txt`, and `<username>_budget.txt`).

## Project Structure

```text
Fintracker-C-/
├── include/
│   ├── models.h         # Data models (User, Transaction, Node) and auth API
│   ├── track.h          # Transaction CRUD, budget, date parsing, stats, and CSV export API
│   ├── charts.h         # Custom QPainter chart widget declarations
│   ├── login_window.h   # Login / Sign Up window declarations
│   └── main_window.h    # Main dashboard & analytics tab declarations
├── src/
│   ├── main.cpp         # Qt application entry point, dark theme QSS, and window navigation
│   ├── auth.cpp         # User registration and login logic (no console I/O)
│   ├── hash_func.cpp    # Donald Knuth multiplicative hash function implementation
│   ├── track.cpp        # Transaction CRUD, statistics, budgeting, and CSV export logic
│   ├── charts.cpp       # Interactive Donut, Monthly Bar, and Balance Line QPainter widgets
│   ├── login_window.cpp # Login / Sign Up Qt Widgets UI
│   └── main_window.cpp  # Overview & Analytics/Charts dashboard UI
├── CMakeLists.txt       # CMake + Qt 6 Widgets build configuration
├── .gitignore           # Ignored build artifacts and local user data files
└── README.md            # Project documentation
```

## Build and Run

Configure and build the project using CMake and Ninja (with Qt 6 installed via MSYS2 UCRT64):

```bash
cmake -B build -G Ninja
cmake --build build
```

Run the compiled executable:

```bash
# Linux / macOS
./build/FinanceTracker

# Windows
.\build\FinanceTracker.exe
```

> **Windows deployment note:** If launching `FinanceTracker.exe` directly outside an MSYS2 terminal, run `windeployqt6.exe build/FinanceTracker.exe` or ensure the MSYS2 `ucrt64\bin` directory is in your `PATH`.
