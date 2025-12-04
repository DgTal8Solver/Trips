#ifndef MENU_H
#define MENU_H

#include <string>

#include "registry.h"
#include "date.h"

namespace menu {
    const std::string CLEAR_CONSOLE = "\033c";

    void main_menu();

    void adding_trip_menu(registry::Trip*& _ptr);
    void table_menu(registry::Trip* _ptr);
    void finding_menu(registry::Trip* _ptr, short field);

    char* get_str_field(int max_len, const std::string& field_name);
    date::Date* get_date_field(const std::string& field_name);
    double get_daylies(const std::string& field_name);
}

#endif //MENU_H