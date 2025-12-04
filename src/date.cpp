#include "date.h"

#include <string>

#include "utils.h"

std::string date::date_str(const date::Date& date) {
    std::string str = (
        utils::num2str(static_cast<long long>(date.days)) + "." + 
        utils::num2str(static_cast<long long>(date.months)) + "." +
        utils::num2str(static_cast<long long>(date.years))
    );
    
    return str;
}