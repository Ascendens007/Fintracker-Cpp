# Fintracker-C-

A modular console-based personal finance tracker written in C++. The application supports multi-user authentication with custom password hashing, expense and income logging, category-based financial statistics, and CSV export for Excel.

## Features

- **User Authentication:** Sign up and log in with duplicate username validation and password confirmation.
- **Custom Password Hashing:** Passwords are hashed before being written to disk using a custom hash table implementation (Donald Knuth's multiplicative method with separate chaining via linked lists).
- **Transaction Management:** Log expenses and income entries with category, description, amount, and date.
- **Financial Statistics:** View transaction history and calculate spending/income summaries per user.
- **Excel Export (CSV):** Export user transaction history into an Excel-compatible `.csv` spreadsheet (`<username>_transactions.csv`) with UTF-8 BOM and semicolon delimiter formatting.
- **Isolated User Storage:** Automatically generates separate transaction files (`<username>_transactions.txt`) for each registered account.

## Project Structure

```text
Fintracker-C-/
├── include/
│   ├── models.h         # Data models (User class, Transaction struct, hash node definitions)
│   └── track.h          # Tracking, statistics, and CSV export declarations
├── src/
│   ├── main.cpp         # Entry point and main navigation menu
│   ├── auth.cpp         # User registration, login flow, and credential storage
│   ├── hash_func.cpp    # Donald Knuth multiplicative hash function implementation
│   └── track.cpp        # Expense/income tracking, file I/O, statistics, and CSV export
├── CMakeLists.txt       # CMake build configuration
├── .gitignore           # Ignored build artifacts and local user data files
└── README.md            # Project documentation
```

## Architecture & Security Note

- **Modular Separation:** Header declarations (`include/`) and implementation files (`src/`) are separated following standard C++ project layout conventions.
- **Encapsulation:** User credentials and file paths are encapsulated inside the `User` class with controlled access via getters and setters.
- **Hashing Implementation:** Password hashing and collision resolution are built from scratch in `src/hash_func.cpp` to practice data structures and algorithms without external dependencies. *(Note: For production systems, standard cryptographic hashing algorithms such as Argon2 or bcrypt with per-user salts should be used instead).*

## Build and Run

Configure and build the project using CMake:

```bash
cmake -B build
cmake --build build
```

Run the compiled executable:

```bash
# Linux / macOS
./build/FinanceTracker

# Windows
.\build\FinanceTracker.exe
```