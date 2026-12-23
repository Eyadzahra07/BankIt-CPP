/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */
#include "BankSystem.h"
#include <iostream>
#include <string>
#include "Enums.h"
#include "Date.h"
#include "Person.h"
#include "Customer.h"
#include "PremiumCustomer.h"
#include "AccountPlan.h"
#include "Transaction.h"
#include "Account.h"
using namespace std;

// Fixed capacities required by the project.
const int maxCustomers = 100;
const int maxPlans = 50;
const int maxAccounts = 100;
const int maxTransactions = 300;
const double defaultOverdraftLimit = 5000.0;

// ---------- input helpers (every read consumes its whole line) ----------

// Reads an int. On wrong input: clears cin, prints an error and returns false.
static bool readInt(const string& prompt, int& value) {
    cout << prompt;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number." << endl;
        return false;
    }
    cin.ignore(10000, '\n');
    return true;
}

// Reads a double with the same error handling as readInt.
static bool readDouble(const string& prompt, double& value) {
    cout << prompt;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number." << endl;
        return false;
    }
    cin.ignore(10000, '\n');
    return true;
}

// Reads a full line of text (may contain spaces). Empty text is refused.
static bool readLine(const string& prompt, string& text) {
    cout << prompt;
    getline(cin, text);
    if (text.empty()) {
        cout << "Input cannot be empty." << endl;
        return false;
    }
    return true;
}

// Reads day, month and year from the user (validity is checked by the caller).
static bool readDate(Date& date) {
    int d, m, y;
    if (!readInt("Day: ", d) || !readInt("Month: ", m) || !readInt("Year: ", y))
        return false;
    date = Date(d, m, y);
    return true;
}

// Takes a Person pointer and calls displayInfo() (polymorphism).
static void showPerson(const Person* person) {
    person->displayInfo();
}

// ---------- constructor and destructor ----------

// Creates the empty fixed-capacity arrays and 4 sample plans (plan 1 is STUDENT).
BankSystem::BankSystem() {
    customers = new Customer*[maxCustomers];
    plans = new AccountPlan*[maxPlans];
    accounts = new Account*[maxAccounts];
    transactions = new Transaction*[maxTransactions];

    customerCount = 0;
    planCount = 0;
    accountCount = 0;
    transactionCount = 0;

    nextCustomerId = 1;
    nextPlanId = 1;
    nextAccountId = 1;
    nextTransactionId = 1;

    plans[planCount++] = new AccountPlan(nextPlanId++, "Student Starter", AccountType::STUDENT, 2.0, 1.0, 100.0);
    plans[planCount++] = new AccountPlan(nextPlanId++, "Gold Savings", AccountType::SAVINGS, 4.5, 5.0, 5000.0);
    plans[planCount++] = new AccountPlan(nextPlanId++, "Basic Current", AccountType::CURRENT, 0.0, 2.0, 500.0);
    plans[planCount++] = new AccountPlan(nextPlanId++, "Silver Savings", AccountType::SAVINGS, 3.0, 3.0, 1000.0);
}

// The controller is the only class that deletes the objects.
BankSystem::~BankSystem() {
    for (int i = 0; i < transactionCount; i++) delete transactions[i];
    for (int i = 0; i < accountCount; i++) delete accounts[i];
    for (int i = 0; i < customerCount; i++) delete customers[i];
    for (int i = 0; i < planCount; i++) delete plans[i];

    delete[] transactions;
    delete[] accounts;
    delete[] customers;
    delete[] plans;
}

// ---------- finder functions (return nullptr when nothing is found) ----------

Customer* BankSystem::findCustomer(int id) const {
    for (int i = 0; i < customerCount; i++)
        if (customers[i]->getId() == id) return customers[i];
    return nullptr;
}

Account* BankSystem::findAccount(int id) const {
    for (int i = 0; i < accountCount; i++)
        if (accounts[i]->getAccountId() == id) return accounts[i];
    return nullptr;
}

AccountPlan* BankSystem::findPlan(int id) const {
    for (int i = 0; i < planCount; i++)
        if (plans[i]->getPlanId() == id) return plans[i];
    return nullptr;
}

Transaction* BankSystem::findTransaction(int id) const {
    for (int i = 0; i < transactionCount; i++)
        if (transactions[i]->getTransactionId() == id) return transactions[i];
    return nullptr;
}

// ---------- helpers ----------

// R9: true if a COMPLETED transfer equal (==) to t already exists.
// Reversed transfers do not count.
bool BankSystem::isDuplicateTransfer(const Transaction& t) const {
    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i]->getType() == TransactionType::TRANSFER &&
            transactions[i]->getStatus() == TransactionStatus::COMPLETED &&
            *transactions[i] == t)
            return true;
    }
    return false;
}

// Gives the account owner one reward point (does nothing for a standard Customer).
void BankSystem::rewardOwner(const Account* account) {
    if (account != nullptr && account->getOwner() != nullptr)
        account->getOwner()->addRewardPoint();
}

// ---------- menu actions ----------

// Menu 1: creates a Customer or a PremiumCustomer.
void BankSystem::registerCustomer() {
    if (customerCount >= maxCustomers) {                       // C3
        cout << "System full: cannot register more customers." << endl;
        return;
    }

    string name, city;
    int occupationChoice, typeChoice;
    if (!readLine("Name: ", name)) return;
    if (!readLine("City: ", city)) return;
    if (!readInt("Occupation (1=STUDENT, 2=EMPLOYEE, 3=SELF_EMPLOYED, 4=RETIRED): ", occupationChoice)) return;
    if (occupationChoice < 1 || occupationChoice > 4) {
        cout << "Invalid occupation choice." << endl;
        return;
    }
    if (!readInt("Type (1=Standard, 2=Premium): ", typeChoice)) return;
    if (typeChoice != 1 && typeChoice != 2) {
        cout << "Invalid customer type." << endl;
        return;
    }

    const string occupationNames[4] = {"STUDENT", "EMPLOYEE", "SELF_EMPLOYED", "RETIRED"};
    Occupation occupation = stringToOccupation(occupationNames[occupationChoice - 1]);

    Customer* customer = nullptr;
    if (typeChoice == 1) {
        customer = new Customer(name, city, nextCustomerId, occupation);
    } else {
        // Premium customer is built from an existing Customer (converting constructor).
        Customer base(name, city, nextCustomerId, occupation);
        customer = new PremiumCustomer(base, defaultOverdraftLimit);
    }

    customers[customerCount++] = customer;
    nextCustomerId++;
    cout << customer->getRole() << " registered with ID " << customer->getId() << "." << endl;
}

// Menu 2: opens an account after checking R1 to R4.
void BankSystem::openAccount() {
    int customerId, planId;
    double openingDeposit;
    if (!readInt("Customer ID: ", customerId) || !readInt("Plan ID: ", planId) ||
        !readDouble("Opening deposit: ", openingDeposit))
        return;

    Customer* customer = findCustomer(customerId);
    if (customer == nullptr) { cout << "Customer not found." << endl; return; }   // C2
    AccountPlan* plan = findPlan(planId);
    if (plan == nullptr) { cout << "Plan not found." << endl; return; }           // C2

    if (accountCount >= maxAccounts || transactionCount >= maxTransactions) {     // C3
        cout << "System full: cannot open a new account." << endl;
        return;
    }
    if (!customer->canOpenAccount()) {                                            // R1
        cout << "R1: a customer can own at most 3 accounts." << endl;
        return;
    }
    if (plan->getType() == AccountType::STUDENT && customer->getOccupation() != Occupation::STUDENT) {   // R2
        cout << "R2: a STUDENT plan can be opened only by a STUDENT customer." << endl;
        return;
    }
    if (openingDeposit <= 0) {                                                    // R4
        cout << "R4: the amount must be greater than zero." << endl;
        return;
    }
    if (openingDeposit < plan->getMinOpeningDeposit()) {                          // R3
        cout << "R3: the opening deposit must be at least " << plan->getMinOpeningDeposit() << "." << endl;
        return;
    }

    // All rules passed: create the account and record the opening deposit as a DEPOSIT.
    Account* account = new Account(nextAccountId, customer, plan, openingDeposit);
    Transaction* deposit = new Transaction(nextTransactionId, TransactionType::DEPOSIT,
                                           openingDeposit, account, nullptr, Date());
    account->addTransaction(deposit);

    accounts[accountCount++] = account;
    transactions[transactionCount++] = deposit;
    customer->addAccount();
    nextAccountId++;
    nextTransactionId++;
    cout << "Account opened with ID " << account->getAccountId() << "." << endl;
}

// Menu 3: anyone can deposit into any account.
void BankSystem::depositMoney() {
    int accountId;
    double amount;
    Date date;
    if (!readInt("Account ID: ", accountId) || !readDouble("Amount: ", amount) || !readDate(date))
        return;

    Account* account = findAccount(accountId);
    if (account == nullptr) { cout << "Account not found." << endl; return; }     // C2
    if (transactionCount >= maxTransactions) {                                    // C3
        cout << "System full: cannot create a new transaction." << endl;
        return;
    }
    if (amount <= 0) { cout << "R4: the amount must be greater than zero." << endl; return; }
    if (!date.isValid()) { cout << "R8: invalid date." << endl; return; }

    Transaction* t = new Transaction(nextTransactionId, TransactionType::DEPOSIT, amount, account, nullptr, date);
    *account += amount;
    account->addTransaction(t);
    transactions[transactionCount++] = t;
    nextTransactionId++;
    rewardOwner(account);
    cout << "Deposit completed." << endl;
    cout << *t << endl;
}

// Menu 4: only the owner can withdraw; amount plus fee must be available (R5).
void BankSystem::withdrawMoney() {
    int customerId, accountId;
    double amount;
    Date date;
    if (!readInt("Customer ID: ", customerId) || !readInt("Account ID: ", accountId) ||
        !readDouble("Amount: ", amount) || !readDate(date))
        return;

    Customer* customer = findCustomer(customerId);
    if (customer == nullptr) { cout << "Customer not found." << endl; return; }   // C2
    Account* account = findAccount(accountId);
    if (account == nullptr) { cout << "Account not found." << endl; return; }     // C2
    if (transactionCount >= maxTransactions) {                                    // C3
        cout << "System full: cannot create a new transaction." << endl;
        return;
    }
    if (!account->isOwnedBy(customer)) {                                          // R6
        cout << "R6: only the owner can withdraw from this account." << endl;
        return;
    }
    if (amount <= 0) { cout << "R4: the amount must be greater than zero." << endl; return; }
    if (!date.isValid()) { cout << "R8: invalid date." << endl; return; }

    double total = amount + account->getPlan()->getTransactionFee();
    if (!account->canWithdraw(total)) {                                           // R5
        cout << "R5: not enough balance (amount plus fee is more than the available balance)." << endl;
        return;
    }

    Transaction* t = new Transaction(nextTransactionId, TransactionType::WITHDRAWAL, amount, account, nullptr, date);
    *account -= total;
    account->addTransaction(t);
    transactions[transactionCount++] = t;
    nextTransactionId++;
    rewardOwner(account);
    cout << "Withdrawal completed." << endl;
    cout << *t << endl;
}

// Menu 5: moves money between two different accounts (R4 to R9).
void BankSystem::transferMoney() {
    int customerId, sourceId, targetId;
    double amount;
    Date date;
    if (!readInt("Customer ID: ", customerId) || !readInt("Source account ID: ", sourceId) ||
        !readInt("Target account ID: ", targetId) || !readDouble("Amount: ", amount) || !readDate(date))
        return;

    Customer* customer = findCustomer(customerId);
    if (customer == nullptr) { cout << "Customer not found." << endl; return; }   // C2
    Account* source = findAccount(sourceId);
    Account* target = findAccount(targetId);
    if (source == nullptr || target == nullptr) {                                 // C2
        cout << "Account not found." << endl;
        return;
    }
    if (transactionCount >= maxTransactions) {                                    // C3
        cout << "System full: cannot create a new transaction." << endl;
        return;
    }
    if (sourceId == targetId) {                                                   // R7
        cout << "R7: the source and the target must be two different accounts." << endl;
        return;
    }
    if (!source->isOwnedBy(customer)) {                                           // R6
        cout << "R6: only the owner can transfer from this account." << endl;
        return;
    }
    if (amount <= 0) { cout << "R4: the amount must be greater than zero." << endl; return; }
    if (!date.isValid()) { cout << "R8: invalid date." << endl; return; }

    double total = amount + source->getPlan()->getTransactionFee();
    if (!source->canWithdraw(total)) {                                            // R5
        cout << "R5: not enough balance (amount plus fee is more than the available balance)." << endl;
        return;
    }

    Transaction* t = new Transaction(nextTransactionId, TransactionType::TRANSFER, amount, source, target, date);
    if (isDuplicateTransfer(*t)) {                                                // R9
        cout << "R9: an identical completed transfer already exists." << endl;
        delete t;
        return;
    }

    *source -= total;
    *target += amount;
    source->addTransaction(t);
    target->addTransaction(t);
    transactions[transactionCount++] = t;
    nextTransactionId++;
    rewardOwner(source);
    cout << "Transfer completed." << endl;
    cout << *t << endl;
}

// Menu 6: reverses a COMPLETED transfer if the target can pay the amount back (R10).
void BankSystem::reverseTransfer() {
    int customerId, transactionId;
    if (!readInt("Customer ID: ", customerId) || !readInt("Transaction ID: ", transactionId))
        return;

    Customer* customer = findCustomer(customerId);
    if (customer == nullptr) { cout << "Customer not found." << endl; return; }   // C2
    Transaction* t = findTransaction(transactionId);
    if (t == nullptr) { cout << "Transaction not found." << endl; return; }       // C2

    if (t->getType() != TransactionType::TRANSFER || t->getStatus() != TransactionStatus::COMPLETED) {   // R10
        cout << "R10: only a COMPLETED transfer can be reversed." << endl;
        return;
    }

    Account* source = t->getAccount();
    Account* target = t->getTargetAccount();
    if (source == nullptr || target == nullptr) {
        cout << "This transfer has no valid accounts." << endl;
        return;
    }
    if (!source->isOwnedBy(customer)) {                                           // R6
        cout << "R6: only the owner can reverse this transfer." << endl;
        return;
    }
    if (!target->canWithdraw(t->getAmount())) {                                   // R10
        cout << "R10: the target account cannot pay the amount back." << endl;
        return;
    }

    // The source gets the total amount back (amount plus fee), the target gives back the amount.
    *source += t->calculateTotalAmount();
    *target -= t->getAmount();
    t->reverse();
    cout << "Transfer reversed." << endl;
}

// Menu 7: prints every plan.
void BankSystem::viewPlans() const {
    if (planCount == 0) { cout << "No plans available." << endl; return; }
    for (int i = 0; i < planCount; i++)
        plans[i]->displayPlan();
}

// Menu 8: prints every account with operator<<.
void BankSystem::viewAllAccounts() const {
    if (accountCount == 0) { cout << "No accounts yet." << endl; return; }
    for (int i = 0; i < accountCount; i++)
        cout << *accounts[i] << endl;
}

// Menu 9: prints the history of one account.
void BankSystem::viewStatement() const {
    int accountId;
    if (!readInt("Account ID: ", accountId)) return;
    Account* account = findAccount(accountId);
    if (account == nullptr) { cout << "Account not found." << endl; return; }     // C2
    account->printStatement();
}

// Menu 10: calls displayInfo() through Person pointers.
void BankSystem::displayAllCustomers() const {
    if (customerCount == 0) { cout << "No customers yet." << endl; return; }
    for (int i = 0; i < customerCount; i++)
        showPerson(customers[i]);
}
