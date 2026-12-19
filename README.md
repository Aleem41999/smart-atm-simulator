# Smart ATM Simulator

A menu-driven console ATM written in C for the Programming Fundamentals lab (CSP-121), Institute of Business Management, Fall 2026.

Accounts are stored in a `struct`, and the data is saved to text files, so balances survive between runs.

## Features
- Register accounts (unique Student ID, 4-digit PIN, opening deposit)
- Login with Student ID + PIN
- Check balance, deposit, withdraw
- Per-account transaction history (date, time, type, amount, balance)
- Accounts saved to `atm_accounts.txt`, history to `atm_history.txt` (created automatically)

## Build and run
```
gcc main.c -o smartatm
./smartatm
```
Or open `main.c` in Dev-C++ 5.11 (TDM-GCC 4.9.2) and press F11.

## Team
| Member | Student ID | Part |
|---|---|---|
| Asbah Akber (Lead) | 20261-41047 | Main menu and registration |
| Syed Abdul Aleem | 20261-40812 | Login session and balance |
| Armaghan Khan | 20261-41999 | Deposit and withdrawal (pointers) |
| Syed Sajjad Jafry | 20261-41025 | File handling and helpers |

Instructor: Ms. Hamna Zahid
