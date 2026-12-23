
/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */

#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include "Date.h"
#include "Enums.h"


class Account;


class Transaction {
private:
    int transactionId;  // unique number of this transaction
    TransactionType type;  // DEPOSIT, WITHDRAWAL or TRANSFER
    double amount;   // the amount only (the fee is calculated separately)
    Account* account;  // pointer to the account (the source account in a transfer)
    Account* targetAccount; // pointer to the receiving account, nullptr unless TRANSFER
    Date date;// composition: the Date object lives inside the Transaction
    TransactionStatus status; // starts as COMPLETED, becomes REVERSED
    static int totalTransactions; // one shared counter for all Transaction objects

public:
// Constructors, copy constructor and destructor
    Transaction();   // default constructor: default values, status COMPLETED
    Transaction(int id, TransactionType transactionType, double transactionAmount,
                Account* sourceAccount, Account* target, const Date& transactionDate);// parameterized constructor: status always starts as COMPLETED
    Transaction(const Transaction& other);// copy constructor: copies the pointers only (we do not own the accounts)
    ~Transaction(); // destructor: only decreases the counter, never deletes the accounts


    double calculateFee() const;
    double calculateTotalAmount() const;

    void reverse();


    bool operator==(const Transaction& other) const;// same type, accounts, amount and date
    bool operator>(const Transaction& other) const;// compares amount + fee

    friend std::ostream& operator<<(std::ostream& os, const Transaction& t);// prints the transaction in one line


    static int getTotalTransactions();


    int getTransactionId() const;
    TransactionType getType() const;
    double getAmount() const;// the amount only (without the fee)
    Account* getAccount() const;// pointer to the (source) account
    Account* getTargetAccount() const; // pointer to the target account (nullptr unless TRANSFER)
    Date getDate() const;// returns a copy of the date
    TransactionStatus getStatus() const;
// Setters (the status changes only through reverse())
    void setTransactionId(int id);
    void setAmount(double newAmount);
    void setDate(const Date& newDate);
};

#endif
