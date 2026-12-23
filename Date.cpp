#include "Date.h"
using namespace std;

Date::Date() {
    day = 1;
    month = 1;
    year = 2026;
}

Date::Date(int d, int m, int y) {
    day = d;
    month = m;
    year = y;
}

int Date::getDay() const
{ return day; }
int Date::getMonth() const
 { return month; }
int Date::getYear() const
{ return year; }


void Date::setDay(int d)
{ day = d; }
void Date::setMonth(int m)
{ month = m; }
void Date::setYear(int y)
{ year = y; }

// Returns true if the date is inside the allowed ranges.
bool Date::isValid() const {
    return day >= 1 && day <= 31 &&
           month >= 1 && month <= 12 &&
           year >= 2020 && year <= 2035;
}

// Two dates are equal when day, month and year all match.
bool Date::operator==(const Date& other) const {
    return day == other.day && month == other.month && year == other.year;
}

// Builds text like "05/03/2026" (adds a leading zero for single digits).
string Date::toString() const {
    string d = (day < 10 ? "0" : "") + to_string(day);
    string m = (month < 10 ? "0" : "") + to_string(month);
    return d + "/" + m + "/" + to_string(year);
}
