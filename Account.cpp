/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra  - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */

#include "Account.h"
#include "Customer.h"
#include "AccountPlan.h"
#include "Transaction.h"
#include <iostream>
#include <iomanip>
using namespace std;

// Default constructor: empty account with an empty history array (capacity 2).
Account::Account() {
    accountId = 0;
    owner = nullptr;
    plan = nullptr;
    balance = 0;
    historyCount = 0;
    historyCapacity = 2;
    history = new Transaction*[historyCapacity];
    for (int i = 0; i < historyCapacity; i++)
        history[i] = nullptr;
}

// Parameterized constructor: the balance starts with the opening deposit.
// The controller (BankSystem) creates the DEPOSIT transaction for it and
// adds it with addTransaction(), so the deposit is NOT added twice here.
Account::Account(int id, Customer* accountOwner, AccountPlan* accountPlan,
                 double openingDeposit) {
    accountId = id;
    owner = accountOwner;
    plan = accountPlan;
    balance = (openingDeposit > 0) ? openingDeposit : 0;
    historyCount = 0;
    historyCapacity = 2;
    history = new Transaction*[historyCapacity];
    for (int i = 0; i < historyCapacity; i++)
        history[i] = nullptr;
}

// Copy constructor: creates a NEW array and copies the pointers
// (not the Transaction objects, Account does not own them).
Account::Account(const Account& other) {
    accountId = other.accountId;
    owner = other.owner;
    plan = other.plan;
    balance = other.balance;
    historyCount = other.historyCount;
    historyCapacity = other.historyCapacity;
    history = new Transaction*[historyCapacity];
    for (int i = 0; i < historyCapacity; i++)
        history[i] = (i < historyCount) ? other.history[i] : nullptr;
}

// Assignment operator: checks self-assignment, then does the same deep copy.
// The new array is built before the old one is deleted.
Account& Account::operator=(const Account& other) {
    if (this == &other)
        return *this;

    Transaction** newHistory = new Transaction*[other.historyCapacity];
    for (int i = 0; i < other.historyCapacity; i++)
        newHistory[i] = (i < other.historyCount) ? other.history[i] : nullptr;

    delete[] history;           // delete only the array, never the transactions
    history = newHistory;

    accountId = other.accountId;
    owner = other.owner;
    plan = other.plan;
    balance = other.balance;
    historyCount = other.historyCount;
    historyCapacity = other.historyCapacity;
    return *this;
}

// Destructor: deletes only the array. The owner, the plan and the
// transactions belong to BankSystem.
Account::~Account() {
    delete[] history;
}

// Getters
int Account::getAccountId() const
{ return accountId; }
Customer* Account::getOwner() const
{ return owner; }
AccountPlan* Account::getPlan() const
{ return plan; }
double Account::getBalance() const
{ return balance; }
int Account::getHistoryCount() const
{ return historyCount; }
int Account::getHistoryCapacity() const
{ return historyCapacity; }

// Returns the transaction at the given position, or nullptr if the index is wrong.
Transaction* Account::getTransaction(int index) const {
    if (index < 0 || index >= historyCount)
        return nullptr;
    return history[index];
}

// Setters
void Account::setAccountId(int id)
{ accountId = id; }
void Account::setOwner(Customer* accountOwner)
{ owner = accountOwner; }
void Account::setPlan(AccountPlan* accountPlan)
{ plan = accountPlan; }

// Adds a transaction pointer to the history.
// Returns false if the pointer is nullptr or is already in the history.
// When the array is full: new array of double size, copy the pointers,
// delete[] the old array.
bool Account::addTransaction(Transaction* t) {
    if (t == nullptr)
        return false;

    for (int i = 0; i < historyCount; i++) {
        if (history[i] == t)
            return false;
    }

    if (historyCount == historyCapacity) {
        int newCapacity = historyCapacity * 2;
        Transaction** bigger = new Transaction*[newCapacity];
        for (int i = 0; i < historyCount; i++)
            bigger[i] = history[i];
        for (int i = historyCount; i < newCapacity; i++)
            bigger[i] = nullptr;
        delete[] history;
        history = bigger;
        historyCapacity = newCapacity;
    }

    history[historyCount] = t;
    historyCount++;
    return true;
}

// Balance plus the owner's overdraft limit (0 for a Standard customer,
// the real limit for a Premium customer, through the virtual function).
double Account::getAvailableBalance() const {
    double overdraft = (owner != nullptr) ? owner->getOverdraftLimit() : 0;
    return balance + overdraft;
}

// True if the amount is positive and not more than the available balance.
bool Account::canWithdraw(double totalAmount) const {
    return totalAmount > 0 && totalAmount <= getAvailableBalance();
}

// Adds money to the balance. A non-positive amount is ignored.
Account& Account::operator+=(double amount) {
    if (amount > 0)
        balance += amount;
    return *this;
}

// Removes money from the balance. A non-positive amount is ignored.
// The business rules (enough balance, overdraft) are checked by the
// controller with canWithdraw() before calling this operator.
Account& Account::operator-=(double amount) {
    if (amount > 0)
        balance -= amount;
    return *this;
}

// Yearly interest = balance * interestRate / 100.
// Returns 0 if the balance is not positive or there is no plan.
double Account::calculateYearlyInterest() const {
    if (balance <= 0 || plan == nullptr)
        return 0;
    return balance * plan->getInterestRate() / 100;
}

// Prints the account summary and every transaction in the history
// (each one is printed with Transaction's operator<<).
void Account::printStatement() const {
    ios_base::fmtflags oldFlags = cout.flags();
    streamsize oldPrecision = cout.precision();
    cout << fixed << setprecision(2);

    cout << "===== Statement for Account " << accountId << " =====" << endl;
    cout << "Owner   : " << (owner != nullptr ? owner->getName() : "N/A") << endl;
    cout << "Plan    : " << (plan != nullptr ? plan->getName() : "N/A") << endl;
    cout << "Balance : " << balance << " EGP" << endl;
    cout << "Transactions: " << historyCount << endl;

    if (historyCount == 0) {
        cout << "No transactions yet." << endl;
    } else {
        for (int i = 0; i < historyCount; i++)
            cout << *history[i] << endl;
    }

    cout.flags(oldFlags);
    cout.precision(oldPrecision);
}

// True if c is the owner of this account.
bool Account::isOwnedBy(const Customer* c) const {
    return c != nullptr && owner == c;
}

// Prints: ID, owner name, plan name, balance, yearly interest, number of transactions.
ostream& operator<<(ostream& os, const Account& a) {
    ios_base::fmtflags oldFlags = os.flags();
    streamsize oldPrecision = os.precision();
    os << fixed << setprecision(2);

    os << "Account " << a.accountId
       << " | Owner: " << (a.owner != nullptr ? a.owner->getName() : "N/A")
       << " | Plan: " << (a.plan != nullptr ? a.plan->getName() : "N/A")
       << " | Balance: " << a.balance << " EGP"
       << " | Yearly interest: " << a.calculateYearlyInterest() << " EGP"
       << " | Transactions: " << a.historyCount;

    os.flags(oldFlags);
    os.precision(oldPrecision);
    return os;
}
