/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */

#include "Transaction.h"
#include "Account.h"
#include "AccountPlan.h"
#include <iostream>
#include <iomanip>
// Definition of the static counter (declared in Transaction.h, defined once here).
int Transaction::totalTransactions = 0;
// Default constructor: default values, the status is COMPLETED.
Transaction::Transaction()
    : transactionId(0), type(TransactionType::DEPOSIT), amount(0.0),
      account(nullptr), targetAccount(nullptr), date(), status(TransactionStatus::COMPLETED) {
    totalTransactions++;
}
// Parameterized constructor: the status always starts as COMPLETED.

Transaction::Transaction(int id, TransactionType transactionType, double transactionAmount,
                         Account* sourceAccount, Account* target, const Date& transactionDate)
    : transactionId(id), type(transactionType), amount(transactionAmount),
      account(sourceAccount), targetAccount(target), date(transactionDate),
      status(TransactionStatus::COMPLETED) {
    totalTransactions++;
}
// Copy constructor: copies the pointers (we do not own the accounts)
// and counts the copy as a new Transaction object.
Transaction::Transaction(const Transaction& other)
    : transactionId(other.transactionId), type(other.type), amount(other.amount),
      account(other.account), targetAccount(other.targetAccount),
      date(other.date), status(other.status) {
    totalTransactions++;
}
// Destructor: only the counter changes. The accounts are never deleted here.
Transaction::~Transaction() {
    totalTransactions--;
}
// 0 for a deposit, otherwise the fee of the account's plan (0 if there is no account or plan).

double Transaction::calculateFee() const {
    if (type == TransactionType::DEPOSIT) return 0.0;// deposits have no fee
    if (account == nullptr) return 0.0;// no account: nothing to read the fee from
    const AccountPlan* plan = account->getPlan(); // the plan of the account
    if (plan == nullptr) return 0.0;// no plan: no fee
    return plan->getTransactionFee();
}

double Transaction::calculateTotalAmount() const {
    return amount + calculateFee();
}
// Marks the transaction as reversed. The controller moves the money.

void Transaction::reverse() {
    status = TransactionStatus::REVERSED;
}
// Same type, accounts, amount and date (the ID and the status are not compared).
// The accounts are compared by address: same pointer = same account.
bool Transaction::operator==(const Transaction& other) const {
    return type == other.type &&
           account == other.account &&
           targetAccount == other.targetAccount &&
           amount == other.amount &&
           date == other.date;
}
// The bigger one is the one with the bigger total amount (amount + fee).

bool Transaction::operator>(const Transaction& other) const {
    return calculateTotalAmount() > other.calculateTotalAmount();
}
// Prints the transaction in one line: ID, type, account IDs, amount, fee, date, status.
// It is a friend function (not a member), so there is no Transaction:: before its name.
std::ostream& operator<<(std::ostream& os, const Transaction& t) {
    std::ios_base::fmtflags oldFlags = os.flags();  // save the old format settings
    std::streamsize oldPrecision = os.precision();
    os << std::fixed << std::setprecision(2);

    os << "Transaction #" << t.transactionId
       << " | " << transactionTypeToString(t.type)
       << " | Account: ";
    if (t.account != nullptr) os << t.account->getAccountId();
    else os << "-";

    if (t.type == TransactionType::TRANSFER) {
        os << " -> ";
        if (t.targetAccount != nullptr) os << t.targetAccount->getAccountId();
        else os << "-";
    }

    os << " | Amount: " << t.amount
       << " | Fee: " << t.calculateFee()
       << " | Date: " << t.date.toString()
       << " | " << transactionStatusToString(t.status);

    os.flags(oldFlags); // restore them
    os.precision(oldPrecision);
    return os; // return the stream so we can chain <<
}
// Static getter: can be called like Transaction::getTotalTransactions().

int Transaction::getTotalTransactions() {
    return totalTransactions;
}

int Transaction::getTransactionId() const { return transactionId; }
TransactionType Transaction::getType() const { return type; }
double Transaction::getAmount() const { return amount; } // the amount only (without the fee)
Account* Transaction::getAccount() const { return account; }// pointer to the (source) account
Account* Transaction::getTargetAccount() const { return targetAccount; }// nullptr unless TRANSFER
Date Transaction::getDate() const { return date; } // returns a copy of the date
TransactionStatus Transaction::getStatus() const { return status; }
// (there is no setter for the status: it changes only through reverse())
void Transaction::setTransactionId(int id) { transactionId = id; }
void Transaction::setAmount(double newAmount) { amount = newAmount; }
void Transaction::setDate(const Date& newDate) { date = newDate; }
