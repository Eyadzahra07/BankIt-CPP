/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra  - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */

#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <iostream>

// Forward declarations: Account only POINTS to these classes (aggregation),
// so their full headers are included in Account.cpp and not here.
// This also avoids circular includes (Transaction points back to Account).
class Customer;
class AccountPlan;
class Transaction;

// Container class: one bank account.
// It keeps the owner, the plan, the balance and a dynamic array of pointers
// to the account's transactions.
// Ownership: Account OWNS only the history array (delete[] in the destructor).
// The owner, the plan and the transactions are NOT owned and are never
// deleted here (the BankSystem controller deletes them).
class Account {
private:
    int accountId;
    Customer* owner;           // not owned (aggregation)
    AccountPlan* plan;         // not owned (aggregation)
    double balance;
    Transaction** history;     // owned array of non-owned Transaction pointers
    int historyCount;          // number of transactions stored
    int historyCapacity;       // size of the array (starts at 2, doubles when full)

public:
    // Constructors, copy control and destructor
    Account();                                                   // default constructor
    Account(int id, Customer* accountOwner, AccountPlan* accountPlan,
            double openingDeposit);                              // parameterized constructor
    Account(const Account& other);                               // copy constructor (deep copy of the array)
    Account& operator=(const Account& other);                    // assignment (self-assignment check + deep copy)
    ~Account();                                                  // destructor (delete[] only)

    // Getters
    int getAccountId() const;
    Customer* getOwner() const;
    AccountPlan* getPlan() const;
    double getBalance() const;
    int getHistoryCount() const;
    int getHistoryCapacity() const;
    Transaction* getTransaction(int index) const;   // nullptr if index is out of range

    // Setters (the balance has no setter: it changes only through += and -=)
    void setAccountId(int id);
    void setOwner(Customer* accountOwner);
    void setPlan(AccountPlan* accountPlan);

    // History
    bool addTransaction(Transaction* t);            // false if nullptr or already stored

    // Balance rules
    double getAvailableBalance() const;             // balance + owner's overdraft limit
    bool canWithdraw(double totalAmount) const;     // positive and not more than available balance

    // Money operations
    Account& operator+=(double amount);             // adds money (ignores amount <= 0)
    Account& operator-=(double amount);             // removes money (ignores amount <= 0)

    // Reports
    double calculateYearlyInterest() const;         // balance * interestRate / 100
    void printStatement() const;                    // prints the account history
    bool isOwnedBy(const Customer* c) const;        // true if c is the owner

    friend std::ostream& operator<<(std::ostream& os, const Account& a);
};

#endif
