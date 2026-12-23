
#ifndef ACCOUNTPLAN_H
#define ACCOUNTPLAN_H

#include <string>
#include "Enums.h"

// Catalogue class: describes one account plan (name, type, interest, fee, minimum deposit).
class AccountPlan {
private:
    int planId;
    std::string name;
    AccountType type;
    double interestRate;       // yearly interest in percent (4.5 means 4.5%)
    double transactionFee;     // fee charged on each withdrawal / transfer
    double minOpeningDeposit;  // minimum amount needed to open an account

public:
    AccountPlan();
    AccountPlan(int id, const std::string& planName, AccountType planType,
                double rate, double fee, double minDeposit);

    int getPlanId() const;
    std::string getName() const;
    AccountType getType() const;
    double getInterestRate() const;
    double getTransactionFee() const;
    double getMinOpeningDeposit() const;

    void setPlanId(int id);
    void setName(const std::string& planName);
    void setType(AccountType planType);
    void setInterestRate(double rate);
    void setTransactionFee(double fee);
    void setMinOpeningDeposit(double minDeposit);

    void displayPlan() const;   // prints the plan in one line
};

#endif
