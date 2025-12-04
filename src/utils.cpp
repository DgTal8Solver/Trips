#include "utils.h"

#include <iostream>
#include <string>
#include <cmath>

#include "date.h"

int utils::utf_len(const std::string& str) {
	int len = 0;
	for(char c : str) {
		// Так как кирилица кодируется двумя байтами, а не одним, как латиница 
		// (причём 1-й байт равен -47 или -48), мы не считаем 1-й байт.
		// Также не считаем 0, так как он информирует об окончании строки.
		len += (c != -48 && c != -47 && c != 0 ? 1 : 0);
	}
	return len;
}

int utils::num_len(long long num) {
    int len = 0;
    num = std::abs(num);
    do {
        ++len;
        num /= 10;
    } while(num > 0);

    return len;
}

std::string utils::num2str(long long num) {
    int len = utils::num_len(num);
    std::string str(len, '0');
    if(num < 0) {
        str += "-";
    }
    
    num = std::abs(num);
    for(int i = len - 1; i >= 0; --i) {
        int digit = num % 10;
        str[i] = static_cast<char>(digit + utils::NUM_TO_STR_COEF);
        num /= 10;
    }

    return str;
}

std::string utils::num2str(double dnum) {
    long long integer = static_cast<long long>(dnum);
    long long fractional = static_cast<long long>((dnum - integer) * 100);

    std::string str = utils::num2str(integer) + "." + utils::num2str(fractional);
    return str;
}

int utils::date_sum(const date::Date& date) {
    int sum = date.years * 1'00'00 + date.months * 1'00 + date.days;
    return sum;
}

long long utils::str2num(const std::string& str) {
    long long num = 0;
    int sign = 1;
    for(int i = 0; i < str.size(); ++i) {
        char ch = str[i];
        if(ch == '\0') {
            continue;
        }
        else if(ch == '.') {
            break;
        }
        else if(ch == '-') {
            sign = -1;
            continue;
        }

        long long value = static_cast<int>(ch) - utils::NUM_TO_STR_COEF;
        if(0 > value || value > 9) {
            return -1;
        }

        num += value * static_cast<long long>(std::pow(10, str.size() - 1 - i));
    }
    return num * sign;
}

double utils::str2Dnum(const std::string& str) {
    bool is_fraction = false;
    int point_pos = std::min(str.find('.'), str.size());
    double num = 0;
    // Реализация без использования map: '0' = 48, '9' = 57 -> (char - 48) = [0; 9]
    for(int i = 0; i < str.size(); ++i) {
        char ch = str[i];
        if(ch == '\0') {
            continue;
        }
        else if(ch == '.') {
            is_fraction = true; 
            continue;
        }

        int value = static_cast<int>(ch) - utils::NUM_TO_STR_COEF;
        if(0 > value || value > 9) {
            std::cerr << "[ ERROR ] Input is not a number!\n";
            num = -1;
            break;
        }

        double digit = value * std::pow(10, point_pos - i - static_cast<int>(!is_fraction));
        num += digit;
    }

    return num;
}