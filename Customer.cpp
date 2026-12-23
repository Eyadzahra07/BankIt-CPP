/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra  - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */

#include "Customer.h"

// Default Constructor
Customer::Customer() : Person()
{
   occupation = Occupation::STUDENT;
   accountsOpened = 0;
}

// Default Constructor
Customer::Customer(string n, string c, int i,Occupation occ): Person(n ,c, i)
{
    occupation = occ;
    accountsOpened = 0;
}

// Display Info
void Customer::displayInfo() const
{
    cout<<"customer name: "<<getName()<<endl;
   cout<<"customer city: "<<getCity()<<endl;
   cout<<"customer id: "<<getId()<<endl;
   cout<<"Accounts Opened : "<<accountsOpened<<endl;
}

// Get Role
string Customer::getRole() const
{
    return "Customer";
}

// Can Open Account
bool Customer::canOpenAccount() const
{
    return accountsOpened < 3;
}

// Add Account
void Customer::addAccount()
{
      if (canOpenAccount())
    {
        accountsOpened++;
        cout << "Account added successfully!" << endl;
    }
    else
    {
        cout << "Cannot open more accounts!" << endl;
    }
}

// Get Overdraft Limit
double Customer::getOverdraftLimit() const
{
    return 0;
}

// Add Reward Point
void Customer::addRewardPoint()
{

}

// Getters
Occupation Customer::getOccupation() const
{
    return occupation;
}

int Customer::getAccountsOpened() const
{
    return accountsOpened;
}

// Setter
void Customer::setOccupation(Occupation occ)
{
    occupation = occ;
}

