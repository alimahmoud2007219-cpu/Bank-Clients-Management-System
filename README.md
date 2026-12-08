# Bank Client Management System
A console-based client management system written in **C++** .It stores data in plain text file and lets view, add, update ,delete and search clients, plus handle basic transactions like deposit and withdraw       

<p align="center">
  <img src="images/main-menu.png" width="450"><br>
  <em>Main menu</em>
</p>

## Features
**Clients Management**
- View all clients in a formatted table
- Add new clients (duplicate account numbers are rejected)
- Update a client's data, with confirmation
- Delete a client, with confirmation
- Find a client by account number

**Transactions management**
- Deposit money into an account
- Withdraw money (blocked if the amount exceeds the balance)
- Show all clients with the total of all balances

## Screenshots

**Clients list**

![Clients list](images/clients-list.png)

**Deleting a client**

![Delete client](images/delete-client.png)

**Transactions menu**

![Transactions menu](images/transactions-menu.png)

## Getting Started

### Requirements
- A C++ compiler such as g++ (MinGW) or Visual Studio
- Windows (the program uses `system("cls")` and `system("pause")`)

### Build and Run 

``` bash
g++ main.cpp -o BankSystem
```
On Windows PowerShell, run it with `.\BankSystem.exe` .

The data file `Data Clients.txt` is created automatically in the same folder when you add your first client.

## Usage

1. Start the program and choose an option from the main menu by entering its number.
2. For client operations (add, update, delete, find), follow the on-screen prompts.
3. Open **Transactions** from the main menu to deposit, withdraw, or view total balances.
4. Choose **Exit** to close the program.

## Data Format

Each client is stored as one line in `Data Clients.txt`, with fields separated by `#//#`:

```
AccountNumber#//#PinCode#//#Phone#//#Name#//#AccountBalance
```
Example:

```
A101#//#1234#//#01000000000#//#John Doe#//#5000.000000
```

## How It Works

- **Load:** the file is read line by line. Each line is split by the delimiter and converted into a `DataClient` struct, 
then stored in a `vector`.
- **Modify:** update, delete, deposit, and withdraw operations work on the vector in memory.
- **Save:** the vector is written back to the file. Deleted clients are skipped using a `MarkClient` flag.
- **Add:** new clients are appended directly to the end of the file.

## Project Structure

```
.
│   gitignore
│   main.cpp
│   main.exe
│   README.md
│   
└───images
        clients-list.png
        delete-client.png
        main-menu.png
        transactions-menu.png

```

## Known Limitations

- Windows only (`cls` and `pause` commands).
- Input validation is minimal: invalid input, such as letters instead of numbers, is not handled yet.
- PIN codes are stored as plain text, so this project is for learning only and is not meant for real banking data.

## Future Improvements

- [ ] Rewrite the project using classes (OOP)
- [ ] Add input validation
- [ ] Add client login with PIN code
- [ ] Make it cross-platform

## Author

Made by [alimahmoud2007219-cpu](https://github.com/alimahmoud2007219-cpu)