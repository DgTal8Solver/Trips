#ifndef UTILS_H
#define UTILS_H

#include <string>

#include "date.h"

namespace utils {
    const double ERR_RATE = 0.01;

    const int NUM_TO_STR_COEF = 48;

    int utf_len(const std::string& str);
    int num_len(long long num);

    std::string num2str(long long num);
    std::string num2str(double num);

    long long str2num(const std::string& str);
    double str2Dnum(const std::string& str);
    
    int date_sum(const date::Date& date);
}

#endif // UTILS_H