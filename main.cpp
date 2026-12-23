/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */
#include <iostream>
#include "BankSystem.h"
using namespace std;

// Prints the 11 menu options.
static void displayMenu() {
    cout << endl;
    cout << "===== BankIt =====" << endl;
    cout << " 1. Register Customer" << endl;
    cout << " 2. Open an Account" << endl;
    cout << " 3. Deposit Money" << endl;
    cout << " 4. Withdraw Money" << endl;
    cout << " 5. Transfer Money" << endl;
    cout << " 6. Reverse a Transfer" << endl;
    cout << " 7. View Account Plans" << endl;
    cout << " 8. View All Accounts" << endl;
    cout << " 9. View Account Statement" << endl;
    cout << "10. View All Customers" << endl;
    cout << "11. Exit" << endl;
}

int main() {
    BankSystem bank;
    int choice = 0;

    while (choice != 11) {
        displayMenu();
        cout << "Choice: ";
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;
            cout << "Invalid input. Please enter a number from 1 to 11." << endl;
            continue;
        }
        cin.ignore(10000, '\n');

        switch (choice) {
            case 1: bank.registerCustomer(); break;
            case 2: bank.openAccount(); break;
            case 3: bank.depositMoney(); break;
            case 4: bank.withdrawMoney(); break;
            case 5: bank.transferMoney(); break;
            case 6: bank.reverseTransfer(); break;
            case 7: bank.viewPlans(); break;
            case 8: bank.viewAllAccounts(); break;
            case 9: bank.viewStatement(); break;
            case 10: bank.displayAllCustomers(); break;
            case 11: cout << "Goodbye." << endl; break;
            default: cout << "Invalid option. Please choose from 1 to 11." << endl;
        }
    }
    return 0;
}
