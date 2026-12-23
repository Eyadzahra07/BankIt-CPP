/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra  - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */

#include "PremiumCustomer.h"

// Default Constructor
PremiumCustomer::PremiumCustomer() : Customer()
{
     overdraftLimit = 5000;
     rewardPoints = 0;
}

// Parameterized Constructor
PremiumCustomer::PremiumCustomer(string n, string c, int i,Occupation occ, double limit) : Customer(n, c, i, occ)
{
    overdraftLimit = limit;
    rewardPoints = 0;
}

// Converting Constructor
PremiumCustomer::PremiumCustomer(const Customer& c, double limit) : Customer(c)
{
    overdraftLimit = limit;
    rewardPoints = 0;
}

// Display Info
void PremiumCustomer::displayInfo() const
{
cout<<"Premium Customer"<<endl;
cout<<"name: "<<getName()<<endl;
cout<<"city: "<<getCity()<<endl;
cout<<"id: "<<getId()<<endl;
cout << "Overdraft Limit: " << overdraftLimit << endl;
cout << "Reward Points: " << rewardPoints << endl;
}

// Get Role
string PremiumCustomer::getRole() const
{
return "Premium";
}
// Get Overdraft Limit
double PremiumCustomer::getOverdraftLimit() const
{
    return overdraftLimit;
}

// Add Reward Point
void PremiumCustomer::addRewardPoint()
{
    rewardPoints++;
}

// Setter
void PremiumCustomer::setOverdraftLimit(double limit)
{
    overdraftLimit = limit;
}

// Getters
int PremiumCustomer::getRewardPoints() const
{
    return rewardPoints;
}
