Personal Expense Tracker

A terminal-based C++ application for recording income and expenses in separate monthly accounts. It saves records in local text files and displays transaction details and category-wise spending summaries.

> Status: Work in progress. Core features are implemented; input validation, menu routing, transaction IDs, and file-handling reliability still need improvements.

## Features

- Create a monthly account with starting income, a budget, and expense categories.
- Add incoming and outgoing transactions to an existing account.
- Record transaction ID, type, date, amount, category, and note.
- Save monthly account information and transactions in text files.
- Display saved monthly account information and transaction details.
- Show spending totals and each category's percentage of total expenses.
- Group unrecognised expense categories under `misc` in the summary.
- Check transaction amounts against available balance. The current check also applies to income and needs correction.

## Built With

- C++17
- Standard Library: file streams, strings, vectors, maps, string streams, and filesystem utilities
- Windows console commands for clearing the screen

## Source Files

| File | Purpose |
|---|---|
| Main source file | Displays the menu and launches the selected operation |
| `startup.cpp` | Creates a monthly account and accepts initial transactions |
| `add.cpp` | Adds transactions to an existing account and updates its balance |
| `display.cpp` | Displays account information, transactions, and spending summaries |
| `TRANSACTION.h` | Defines transaction fields |
| `DATE.h` | Extracts day, month, and year from a date string; validation is not implemented |

## Building and Running

The current source targets Windows and uses `system("cls")`.

1. Open the project in Visual Studio with the C++ desktop development tools installed.
2. Enable the C++17 language standard or later.
3. Keep the source and header files in their expected relative locations.
4. Build and run the console application.

### Current build considerations

- The entry point currently uses `void main()`, which is not standard C++. Change it to return `int` for standards-compliant builds.
- The main source includes `startup.cpp`, `add.cpp`, and `display.cpp` directly. While this arrangement remains, exclude those three files from separate compilation to avoid duplicate definitions. A future improvement is to use headers and compile source files separately.
- The main source reads a hard-coded local `P2database.txt` path, but does not use the result. That file is not required by the shown application logic; the unused read should be removed.

## Usage

Monthly accounts use a label such as `December26`. Use the same spelling and capitalisation when reopening an account.

The intended menu operations are:

1. Create a monthly account.
2. Add transactions to an existing month.
3. View a monthly account and spending summary.

**Known menu issue:** The current implementation uses `0` to add transactions, despite displaying option `2`. Selecting `1` creates an account and then also opens the display prompt. Menu routing needs correction.

Transaction types are `1` for outgoing and `2` for incoming. Dates are entered as `DD-MM-YY`. The current input accepts integer amounts, so use whole rupees consistently; decimal amounts are not supported. Categories and notes currently accept only a single word.

## Data Storage

Files are stored relative to the application's working directory:

| File | Contents |
|---|---|
| `<month>base.txt` | Month, starting income, available balance, budget, and categories |
| `<month>.txt` | Colon-separated transaction records |
| `dupe.txt` | Temporary file used when updating the account balance |

Each transaction record contains:

```text
ID:TYPE:DATE:AMOUNT:CATEGORY:NOTE
```

Example using fictional data:

```text
1:1:03-12-26:150:Food:Lunch
```

The percentage in the spending summary is the category's share of total recorded expenses, not its share of the budget. Incoming transactions are excluded from this spending summary.

## Known Limitations

- Transactions cannot yet be edited or deleted.
- A budget is stored, but budget-crossing alerts are not implemented.
- Automatic balance carryover between months is not implemented.
- Income larger than the available balance is incorrectly rejected.
- Transaction IDs can repeat between sessions and increment twice during entry.
- Creating an existing month can overwrite its base information while retaining old transactions.
- Empty, missing, or malformed files are not handled safely in every operation.
- Date, transaction type, category, and numeric input validation need improvement.
- Notes cannot currently contain spaces or be left empty, and the detail display does not print the saved note.
- Transactions and the available balance are saved separately, so an interrupted session can leave them inconsistent.

## Planned Improvements

- Correct menu routing, income checks, and ID assignment.
- Validate inputs and safely handle file errors.
- Prevent accidental overwriting of existing accounts.
- Support optional notes containing spaces.
- Store money consistently as integer paise.
- Add editing, deletion, budget alerts, and monthly carryover.

## Learning Focus

This project provides practice with C++ classes, file persistence, text parsing, STL containers, category-based aggregation, and terminal interaction.
