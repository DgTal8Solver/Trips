#ifndef REGISTRY_H
#define REGISTRY_H

#include <string>

#include "date.h"

namespace registry {
    //! Константы для таблицы

    const int FIO_COLUMN_WIDTH = 60;
    const int DESTINATION_COLUMN_WIDTH = 60;
    const int PURPOSE_COLUMN_WIDTH = 40;
    const int DEPARTURE_DATE_COLUMN_WIDTH = 16;
    const int RETURN_DATE_COLUMN_WIDTH = 16;
    const int DAYLIES_COLUMN_WIDTH = 9;

    //! Ограничение длины ФИО

    const int MIN_NAME_LEN = 5;
    const int MAX_NAME_LEN = 60;

    //! Ограничение длины Места нахождения

    const int MIN_DESTINATION_LEN = 0;
    const int MAX_DESTINATION_LEN = 60;

    //! Ограничение длины Цели

    const int MIN_PURPOSE_LEN = 0;
    const int MAX_PURPOSE_LEN = 40;

    //! Ограничение даты

    const short MIN_YEAR = 2020;
    const short MAX_YEAR = 2030;

    //! Ограничение размера суточных

    const double MIN_DAYLIES = 0.00;
    const double MAX_DAYLIES = 100'000.00;

    
    struct Trip {
        std::string name;
        std::string destination;
        std::string purpose;

        date::Date departure_date;
        date::Date return_date;

        double daylies;
        Trip* next;
    };

    Trip* add_trip(Trip*& head, const Trip& data);
    Trip* add_trip(
        Trip*& head,

        const std::string& name,
        const std::string& destination = "",
        const std::string& purpose = "",

        const date::Date& departure_date = date::Date{},
        const date::Date& return_date = date::Date{},

        double daylies = 0.00
    );

    void del(Trip*& data);
    
    void table_row(const std::string* fields, const int* widths);
    void fill_filds(std::string* fields, const Trip& trip);
    void sort(Trip*& _ptr, short field, bool reverse = false);

    bool is_valid_fio(const std::string& fio, int min_len, int max_len);
    bool is_valid_date(const date::Date& date, int min_year, int max_year);
    int date_comprassion(const date::Date& first, const date::Date& second);

    Trip* find(Trip* _ptr, short str_field, const std::string& criteria);
    Trip* find(Trip* _ptr, short data_field, const date::Date& criteria);
    void show_all(Trip* data);
}

namespace sort_fields {
    //! Поле, по которому будет проводиться сортировка

    const short NAME = 0xAA;
    const short DESTINATION = 0xAB;
    const short PURPOSE = 0xAC;
    const short DEPARTURE_DATE = 0xAD;
    const short RETURN_DATE = 0xAE;
    const short DAYLIES = 0xAF;
}

#endif // REGISTRY_H