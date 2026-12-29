# Bank Account System

A small console program in C++ that keeps bank accounts, moves money between them, and writes every operation to a log file.

## What it does

- Loads the saved accounts from `accounts.txt` when it starts.
- Menu:
  - `1` create an account (number, owner, opening balance)
  - `2` deposit
  - `3` withdraw
  - `4` transfer between two accounts
  - `5` show all accounts
  - `6` show the transaction log
  - `0` save and exit
- Checks the balance before a withdrawal or a transfer and refuses when there is not enough money.
- Refuses a transfer to the same account, an unknown account number, and an amount of zero or less.
- Appends one line per operation to `transactions.txt`.

## How to build and run

You need a C++ compiler. With g++:

```bash
g++ -std=c++17 main.cpp -o bank
./bank
```

## File formats

`accounts.txt`, one account per line:

```
1001|Youssef Ahmed|450.50
```

`transactions.txt`, one operation per line, appended:

```
OPEN 1001 Youssef Ahmed balance=500.00
DEPOSIT 1001 100.50 balance=600.50
TRANSFER 1001->1002 150.00 balance=450.50
```

## What I learned

- Splitting money operations into functions keeps the menu loop short and the rules in one place.
- Checking the balance before changing it, and never letting a transfer leave an account negative.
- Appending to a file with `ofstream out(LOG_FILE, ios::app)` so the log survives between runs.
- Formatting money with `ostringstream` and `setprecision(2)` instead of printing raw doubles.

## Interview question

**Why keep money in integer cents instead of a `double`?**

Because a `double` cannot represent 0.10 exactly, and after enough deposits and withdrawals the rounding error shows up in a balance that is off by a cent. Storing cents as an integer makes every addition and subtraction exact, and the only conversion happens when the balance is printed.

