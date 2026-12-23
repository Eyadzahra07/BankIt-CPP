
#include "AccountPlan.h"
#include <iostream>
#include <iomanip>
using namespace std;

AccountPlan::AccountPlan() {
    planId = 0;
    name = "";
    type = AccountType::SAVINGS;
    interestRate = 0;
    transactionFee = 0;
    minOpeningDeposit = 0;
}

AccountPlan::AccountPlan(int id, const string& planName, AccountType planType,
                         double rate, double fee, double minDeposit) {
    planId = id;
    name = planName;
    type = planType;
    interestRate = rate;
    transactionFee = fee;
    minOpeningDeposit = minDeposit;
}

int AccountPlan::getPlanId() const
{ return planId; }
string AccountPlan::getName() const
{ return name; }
AccountType AccountPlan::getType() const
{ return type; }
double AccountPlan::getInterestRate() const
{ return interestRate; }
double AccountPlan::getTransactionFee() const
{ return transactionFee; }
double AccountPlan::getMinOpeningDeposit() const
{ return minOpeningDeposit; }

void AccountPlan::setPlanId(int id)
{ planId = id; }
void AccountPlan::setName(const string& planName)
{ name = planName; }
void AccountPlan::setType(AccountType planType)
{ type = planType; }
void AccountPlan::setInterestRate(double rate)
{ interestRate = rate; }
void AccountPlan::setTransactionFee(double fee)
{ transactionFee = fee; }
void AccountPlan::setMinOpeningDeposit(double minDeposit)
{ minOpeningDeposit = minDeposit; }

// Prints one line like:
// 2 | Gold Savings | SAVINGS | 4.50% interest | 5.00 EGP fee | min 5000.00 EGP
void AccountPlan::displayPlan() const {
    cout<<fixed << setprecision(2);
    cout << planId << " | " << name << " | " << accountTypeToString(type)
         << " | " << interestRate << "% interest"
         << " | " << transactionFee << " EGP fee"
         << " | min " << minOpeningDeposit << " EGP" << endl;
}
