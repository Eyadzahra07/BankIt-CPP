#ifndef DATE_H
#define DATE_H

#include <string>

// Value class: represents a calendar date (day, month, year).
class Date {
private:
    int day;
    int month;
    int year;

public:
    Date();                          // default constructor
    Date(int d, int m, int y);       // parameterized constructor

    int getDay() const;
    int getMonth() const;
    int getYear() const;
    void setDay(int d);
    void setMonth(int m);
    void setYear(int y);

    bool isValid() const;                       // day 1-31, month 1-12, year 2020-2035
    bool operator==(const Date& other) const;   // same day, month and year
    std::string toString() const;               // example: "15/03/2026"
};

#endif
