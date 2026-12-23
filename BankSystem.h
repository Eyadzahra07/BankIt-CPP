/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */
#ifndef BANKSYSTEM_H
#define BANKSYSTEM_H

// Forward declarations: BankSystem only holds pointers to these classes.
class Customer;
class AccountPlan;
class Account;
class Transaction;

// Controller class: owns every object in the program and runs the menu actions.
class BankSystem {
private:
    Customer** customers;          // holds Customer and PremiumCustomer objects
    AccountPlan** plans;
    Account** accounts;
    Transaction** transactions;

    int customerCount;
    int planCount;
    int accountCount;
    int transactionCount;

    int nextCustomerId;            // automatic IDs, all start at 1
    int nextPlanId;
    int nextAccountId;
    int nextTransactionId;

    bool isDuplicateTransfer(const Transaction& t) const;
    void rewardOwner(const Account* account);

public:
    BankSystem();
    ~BankSystem();
    BankSystem(const BankSystem&) = delete;              // the controller is never copied
    BankSystem& operator=(const BankSystem&) = delete;

    Customer* findCustomer(int id) const;
    Account* findAccount(int id) const;
    AccountPlan* findPlan(int id) const;
    Transaction* findTransaction(int id) const;

    void registerCustomer();
    void openAccount();
    void depositMoney();
    void withdrawMoney();
    void transferMoney();
    void reverseTransfer();
    void viewPlans() const;
    void viewAllAccounts() const;
    void viewStatement() const;
    void displayAllCustomers() const;
};

#endif
