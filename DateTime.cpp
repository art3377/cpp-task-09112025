#include <iostream>
#include <array>

class DateTime {
private:
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;

    bool isValidDate(int y, int m, int d) const {
        if (m < 1 || m > 12) return false;
        if (d < 1) return false;
        static const std::array<int, 12> daysInMonth = {31,28,31,30,31,30,31,31,30,31,30,31};
        int maxDay = daysInMonth[m - 1];
        // Leap year adjustment for February
        if (m == 2 && isLeapYear(y)) maxDay = 29;
        return d <= maxDay;
    }

    bool isLeapYear(int y) const {
        return (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
    }

    bool isValidTime(int h, int min, int sec) const {
        return (h >= 0 && h <= 23) && (min >= 0 && min <= 59) && (sec >= 0 && sec <= 59);
    }

public:
    // Default constructor sets 2025-01-01 00:00:00
    DateTime() : year(2025), month(1), day(1), hour(0), minute(0), second(0) {}

    // Constructor with arguments including validation
    DateTime(int y, int m, int d, int h, int min, int sec) {
        if (!isValidDate(y, m, d)) {
            throw std::invalid_argument("Invalid date");
        }
        if (!isValidTime(h, min, sec)) {
            throw std::invalid_argument("Invalid time");
        }
        year = y;
        month = m;
        day = d;
        hour = h;
        minute = min;
        second = sec;
    }

    // Setter methods for date and time with validation
    void setDate(int y, int m, int d) {
        if (!isValidDate(y, m, d)) {
            throw std::invalid_argument("Invalid date");
        }
        year = y;
        month = m;
        day = d;
    }

    void setTime(int h, int min, int sec) {
        if (!isValidTime(h, min, sec)) {
            throw std::invalid_argument("Invalid time");
        }
        hour = h;
        minute = min;
        second = sec;
    }

    // Getter methods for date and time
    int getYear() const { return year; }
    int getMonth() const { return month; }
    int getDay() const { return day; }
    int getHour() const { return hour; }
    int getMinute() const { return minute; }
    int getSecond() const { return second; }

    // Checks for holidays
    bool isHoliday() const {
        // Fixed holidays regardless of year
        // January 1, March 8, February 23, May 1, May 9, June 12, November 4
        if ((month == 1 && day == 1) ||
            (month == 3 && day == 8) ||
            (month == 2 && day == 23) ||
            (month == 5 && (day == 1 || day == 9)) ||
            (month == 6 && day == 12) ||
            (month == 11 && day == 4))
            return true;
        return false;
    }

    // Checks for night time: 23:00 to 5:00 inclusive is considered night
    bool isNight() const {
        return (hour >= 23 || hour <= 5);
    }
};

int main() {
    DateTime dt;
    dt.setDate(2025, 1, 1);
    dt.setTime(23, 30, 0);

    std::cout << "Holiday? " << (dt.isHoliday() ? "Yes" : "No") << std::endl;
    std::cout << "Night? " << (dt.isNight() ? "Yes" : "No") << std::endl;

    return 0;
}