# Fintracker-C-

A modular console-based personal finance tracker written in C++. The application supports multi-user authentication with password hashing, expense and income logging, and category-based financial statistics stored in local text files.

## Features

- **User Authentication:** Sign up and log in with duplicate username validation and password confirmation.
- **Custom Password Hashing:** Passwords are hashed before being written to disk using a custom hash table implementation (Donald Knuth's multiplicative method with separate chaining via linked lists).
- **Transaction Management:** Log expenses and income entries with category, description, amount, and date.
- **Financial Statistics:** View transaction history and calculate spending/income summaries per user.
- **Isolated User Storage:** Automatically generates separate transaction files (`<username>_transactions.txt`) for each registered account.

## Project Structure

```text
Fintracker-C-/
├── main.cpp         # Entry point and main navigation menu
├── models.h         # Data models (User class, Transaction struct, hash node definitions)
├── auth.cpp         # User registration, login flow, and credential storage
├── hash_func.cpp    # Donald Knuth multiplicative hash function implementation
└── track.cpp        # Expense/income tracking, file I/O, and statistics
```

## Architecture & Security Note

- **Encapsulation:** User credentials and file paths are encapsulated inside the `User` class with controlled access via getters and setters.
- **Hashing Implementation:** Password hashing and collision resolution are built from scratch in `hash_func.cpp` to practice data structures and algorithms without external dependencies. *(Note: For production systems, standard cryptographic hashing algorithms such as Argon2 or bcrypt with per-user salts should be used instead).*

## Build and Run

Compile all source files together using `g++`:

```bash
g++ main.cpp auth.cpp track.cpp hash_func.cpp -o tracker
```

Run the compiled executable:

```bash
./tracker
```