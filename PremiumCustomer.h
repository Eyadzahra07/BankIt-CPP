/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra  - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */

#ifndef PREMIUMCUSTOMER_H_INCLUDED
#define PREMIUMCUSTOMER_H_INCLUDED
#include "Customer.h"
#include <iostream>
#include <string>
#include "Enums.h"

class PremiumCustomer : public Customer
{
    private:
   double overdraftLimit;
   int rewardPoints;

    public:
        // Default Constructor
         PremiumCustomer();

        // Parameterized Constructor
         PremiumCustomer(string n, string c, int i,Occupation occ, double limit);

        // Converting Constructor
          PremiumCustomer(const Customer& c, double limit);

        // Override Functions
          void displayInfo() const override;
          string getRole() const override;
          double getOverdraftLimit()const override;
          void addRewardPoint() override;

         //setter
          void setOverdraftLimit(double limit);

         // Getters
          int getRewardPoints() const;
};


#endif // PREMIUMCUSTOMER_H_INCLUDED
