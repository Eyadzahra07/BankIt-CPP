# BankIt-CPP

A console-based online banking system written in C++ as a university OOP term project (team of 5).

Customers can register, open accounts under different plans, deposit, withdraw, transfer money, and reverse a mistaken transfer. Premium customers get an overdraft limit and earn reward points.

## Features

- Register a Standard or Premium customer
- Open an account with a plan (Student, Savings, Current), with eligibility and minimum-deposit checks
- Deposit, withdraw and transfer money, with a fee per withdrawal and transfer
- Reverse a completed transfer
- View plans, accounts, account statements and customers
- Input validation: wrong input never crashes the program

## OOP concepts used

- **Inheritance and polymorphism:** abstract base class `Person` -> `Customer` -> `PremiumCustomer`, with virtual functions and a virtual destructor
- **Composition:** `Transaction` owns its `Date`
- **Aggregation:** `Transaction` and `Account` only point to other objects and never delete them
- **Dynamic memory:** `Account` keeps its history in a raw dynamic array that doubles when full
- **Rule of three:** copy constructor, `operator=` and destructor with a deep copy
- **Operator overloading:** `==`, `>`, `<<`, `+=`, `-=`
- **Static members** and **`enum class`** with conversion helpers
- No `std::vector`: raw arrays only

## Classes

| Class | Role |
|---|---|
| `Person` | Abstract base class |
| `Customer` | Standard customer |
| `PremiumCustomer` | Customer with overdraft and reward points |
| `Date` | Value class |
| `AccountPlan` | Plan catalogue (name, type, interest, fee, minimum deposit) |
| `Transaction` | A deposit, a withdrawal or a transfer |
| `Account` | Bank account with a dynamic transaction history |
| `BankSystem` | Controller: stores everything, checks the business rules and runs the menu |

## Build and run

Requires a compiler with C++11 support.

```
g++ -std=c++11 *.cpp -o bankit
./bankit
```

Or open the files in Code::Blocks and press Build and Run.

## My part

I worked on the **`Transaction`** class: fee and total amount calculation, the `==`, `>` and `<<` operators, the static transaction counter, composition with `Date`, aggregation with `Account`, and the copy constructor and destructor.

## Team

Team of 5 students: Team member 1, Team member 2, Team member 3, Team member 4, Team member 5.
