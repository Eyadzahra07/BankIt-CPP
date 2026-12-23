/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra  - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */

#ifndef CUSTOMER_H_INCLUDED
#define CUSTOMER_H_INCLUDED

#include <iostream>
#include <string>
#include "Person.h"
#include "Enums.h"
using namespace std;
class Customer : public Person
{
private:
    Occupation occupation;
    int accountsOpened;

    public:

     // Default Constructor
     Customer();

      // Parameterized Constructor
      Customer(string n, string c, int i,Occupation occ);

      // Override
      void displayInfo() const override;
      string getRole() const override;

       // Account Functions
       bool canOpenAccount() const;
       void addAccount();

       // Virtual Functions
       virtual double getOverdraftLimit() const;
       virtual void addRewardPoint();

       // Setter
       void setOccupation(Occupation occ);

       // Getters
       Occupation getOccupation() const;
       int getAccountsOpened() const;

};


#endif // CUSTOMER_H_INCLUDED
