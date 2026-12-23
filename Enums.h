/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra  - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */
#ifndef ENUMS_H
#define ENUMS_H

#include <string>

enum class AccountType { SAVINGS, CURRENT, STUDENT };
enum class Occupation { STUDENT, EMPLOYEE, SELF_EMPLOYED, RETIRED };
enum class TransactionType { DEPOSIT, WITHDRAWAL, TRANSFER };
enum class TransactionStatus { COMPLETED, REVERSED };

inline std::string accountTypeToString(AccountType t) {
    if (t == AccountType::CURRENT) return "CURRENT";
    if (t == AccountType::STUDENT) return "STUDENT";
    return "SAVINGS";
}
inline AccountType stringToAccountType(const std::string& s) {
    if (s == "CURRENT") return AccountType::CURRENT;
    if (s == "STUDENT") return AccountType::STUDENT;
    return AccountType::SAVINGS;
}

inline std::string occupationToString(Occupation o) {
    if (o == Occupation::EMPLOYEE) return "EMPLOYEE";
    if (o == Occupation::SELF_EMPLOYED) return "SELF_EMPLOYED";
    if (o == Occupation::RETIRED) return "RETIRED";
    return "STUDENT";
}
inline Occupation stringToOccupation(const std::string& s) {
    if (s == "EMPLOYEE") return Occupation::EMPLOYEE;
    if (s == "SELF_EMPLOYED") return Occupation::SELF_EMPLOYED;
    if (s == "RETIRED") return Occupation::RETIRED;
    return Occupation::STUDENT;
}

inline std::string transactionTypeToString(TransactionType t) {
    if (t == TransactionType::WITHDRAWAL) return "WITHDRAWAL";
    if (t == TransactionType::TRANSFER) return "TRANSFER";
    return "DEPOSIT";
}
inline TransactionType stringToTransactionType(const std::string& s) {
    if (s == "WITHDRAWAL") return TransactionType::WITHDRAWAL;
    if (s == "TRANSFER") return TransactionType::TRANSFER;
    return TransactionType::DEPOSIT;
}

inline std::string transactionStatusToString(TransactionStatus s) {
    return (s == TransactionStatus::REVERSED) ? "REVERSED" : "COMPLETED";
}
inline TransactionStatus stringToTransactionStatus(const std::string& s) {
    return (s == "REVERSED") ? TransactionStatus::REVERSED : TransactionStatus::COMPLETED;
}

#endif
