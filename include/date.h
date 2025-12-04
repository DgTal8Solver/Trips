#ifndef DATE_H
#define DATE_H

#include <string>

namespace date {
    struct Date {
        unsigned short days = 1;
        unsigned short months = 1;
        unsigned short years = 2020;
    };

    std::string date_str(const Date& date);
}

#endif // DATE_H