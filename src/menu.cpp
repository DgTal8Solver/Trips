#include "menu.h"

#include <iostream>
#include <cmath>

#include "registry.h"
#include "date.h"
#include "utils.h"

void menu::main_menu() {
    registry::Trip* trips = nullptr;

    registry::add_trip(
        trips,
        "А А АА"
    );
    registry::add_trip(
        trips,
        "В В ВВ"
    );
    registry::add_trip(
        trips,
        "Б Б ББ"
    );

    registry::sort(trips, sort_fields::NAME);

    char* input = new char[3] {'\0'};
    int choice;
    while(true) {
        std::cout << menu::CLEAR_CONSOLE;
        std::cout <<    "[1] Добавить командировку     \n" <<
                        "[2] Просмотреть командировки  \n" <<
                        "[3] Найти по ФИО              \n" <<
                        "[4] Найти по месту назначения \n" <<
                        "[0] Выход                     \n";
        
        for(int i = 0; i < 3; ++i) {
            char ch;
            std::cin.get(ch);
            if(ch == '\n') {
                break;
            }
            else if(i == 2) {
                while(ch != '\n') {
                    std::cin.get(ch);
                }
                break;
            }
            else {
                input[i] = ch;
            }
        }
        choice = utils::str2num(input);

        // Очищаем input
        for(int i = 0; i < 3; ++i) {
            input[i] = '\0';
        }

        switch(choice) {
            // Добавление командировки
            case 1: {
                menu::adding_trip_menu(trips);
                break;
            }
            // Вывод списка командировок
            case 2: {
                menu::table_menu(trips);
                break;
            }
            // Поиск по ФИО
            case 3: {
                menu::finding_menu(trips, sort_fields::NAME);
                break;
            }
            // Поиск по месту назначения
            case 4: {
                menu::finding_menu(trips, sort_fields::DESTINATION);
                break;
            }
            // Выход
            case 0: {
                registry::del(trips);
                return;
            }
            // ...
            default: {
                std::cout << "Нет такого действия!!!\n";
                system("pause");
            }
        }
    }
}

void menu::adding_trip_menu(registry::Trip*& _ptr) {
    using namespace sort_fields;
    int* fields = new int[] {
        NAME,
        DESTINATION,
        PURPOSE,
        DEPARTURE_DATE,
        RETURN_DATE,
        DAYLIES
    };

    // Выделение памяти для двумерного массива
    char** str_fields = new char*[3];
    date::Date** date_fields = new date::Date*[2];
    for(int i = 0; i < 2; ++i) {
        date_fields[i] = nullptr;
    }
    double daylies = 0.0;

    for(int i = 0; i < 6; ++i) {
        std::cout << menu::CLEAR_CONSOLE;
        switch(fields[i]) {
            case NAME: {
                char* input = menu::get_str_field(registry::MAX_NAME_LEN, "ФИО");
                while(!registry::is_valid_fio(input, registry::MIN_NAME_LEN, registry::MAX_NAME_LEN)) {
                    std::cout << menu::CLEAR_CONSOLE;
                    std::cout << "Некорректное ФИО! " << 
                                 "Должны быть только буквы, " << 
                                 "длина от " << registry::MIN_NAME_LEN << 
                                 " до " << registry::MAX_NAME_LEN << " символов.\n";

                    delete[] input;
                    input = menu::get_str_field(registry::MAX_NAME_LEN, "ФИО");
                }
                str_fields[0] = input;

                break;
            }
            case DESTINATION: {
                char* input = menu::get_str_field(registry::MAX_DESTINATION_LEN, "Место нахождения");
                int size = utils::utf_len(input);
                while(registry::MIN_DESTINATION_LEN > size && size > registry::MAX_DESTINATION_LEN) {
                    std::cout << menu::CLEAR_CONSOLE;
                    std::cout << "Некорректные данные! " << 
                                 "Длина должна быть от " << registry::MIN_DESTINATION_LEN <<
                                 " до " << registry::MAX_DESTINATION_LEN << " символов.\n";

                    delete[] input;
                    input = menu::get_str_field(registry::MAX_DESTINATION_LEN, "Место нахождения");
                    size = utils::utf_len(input);
                }
                str_fields[1] = input;
                break;
            }
            case PURPOSE: {
                char* input = menu::get_str_field(registry::MAX_PURPOSE_LEN, "Цель поездки");
                int size = utils::utf_len(input);
                while(registry::MIN_PURPOSE_LEN > size && size > registry::MAX_PURPOSE_LEN) {
                    std::cout << menu::CLEAR_CONSOLE;
                    std::cout << "Некорректные данные! " << 
                                 "Длина должна быть от " << registry::MIN_PURPOSE_LEN <<
                                 " до " << registry::MAX_PURPOSE_LEN << " символов.\n";

                    delete[] input;
                    input = menu::get_str_field(registry::MAX_PURPOSE_LEN, "Цель поездки");
                    size = utils::utf_len(input);
                }
                str_fields[2] = input;
                break;
            }

            case DEPARTURE_DATE: {
                date::Date* input = menu::get_date_field("Дата прибытия");
                while(!registry::is_valid_date(*input, registry::MIN_YEAR, registry::MAX_YEAR)) {
                    std::cout << menu::CLEAR_CONSOLE;
                    std::cout << "Некорректная дата!\n";

                    delete[] input;
                    input = menu::get_date_field("Дата прибытия");
                }
                date_fields[0] = input;
                break;
            }
            case RETURN_DATE: {
                date::Date* input = menu::get_date_field("Дата окончания");

                bool is_valid = registry::is_valid_date(*input, registry::MIN_YEAR, registry::MAX_YEAR);
                bool is_bigger = registry::date_comprassion(*date_fields[0], *input) < 0;
                while(!is_valid || !is_bigger) {
                    if(!is_valid) {
                        std::cout << menu::CLEAR_CONSOLE;
                        std::cout << "Некорректная дата!\n";
                    }
                    if(!is_bigger) {
                        std::cout << menu::CLEAR_CONSOLE;
                        std::cout << "Дата окончания должна быть больше даты начала!\n";
                    }

                    delete[] input;
                    input = menu::get_date_field("Дата окончания");

                    is_valid = registry::is_valid_date(*input, registry::MIN_YEAR, registry::MAX_YEAR);
                    is_bigger = registry::date_comprassion(*date_fields[0], *input) < 0;
                }
                date_fields[1] = input;
                break;
            }
            
            case DAYLIES: {
                double input = menu::get_daylies("Суточные");
                while(registry::MIN_DAYLIES > input || input > registry::MAX_DAYLIES) {
                    std::cout << menu::CLEAR_CONSOLE;
                    std::cout << "Некорректное значение суточных! " << 
                                 "Значение должно быть в диапазоне " << 
                                 "от " << utils::num2str(registry::MIN_DAYLIES) << 
                                 " до " << utils::num2str(registry::MAX_DAYLIES) << "\n";
                    
                    input = menu::get_daylies("Суточные");
                }
                daylies = input;
                break;
            }
        }
    }

    registry::Trip new_trip {
        str_fields[0],
        str_fields[1],
        str_fields[2],
        *date_fields[0],
        *date_fields[1],
        daylies
    };
    registry::add_trip(_ptr, new_trip);
    registry::sort(_ptr, sort_fields::NAME);

    delete[] fields;

    for(int i = 0; i < 3; ++i) {
        delete[] str_fields[i];
    }
    delete[] str_fields;

    for(int i = 0; i < 2; ++i) {
        delete[] date_fields[i];
    }
    delete[] date_fields;
}

void menu::table_menu(registry::Trip* _ptr) {
    std::cout << menu::CLEAR_CONSOLE;
    registry::show_all(_ptr);
    system("pause");
}

void menu::finding_menu(registry::Trip* _ptr, short field) {
    using namespace sort_fields;

    int min_len;
    int max_len;
    std::string field_name;
    switch(field) {
        case NAME: {
            min_len = registry::MIN_NAME_LEN;
            max_len = registry::MAX_NAME_LEN;
            field_name = "ФИО";
            break;
        }
        case DESTINATION: {
            min_len = registry::MIN_DESTINATION_LEN;
            max_len = registry::MAX_DESTINATION_LEN;
            field_name = "Место нахождения";
            break;
        }
        default: {
            return;
        }
    }

    std::cout << menu::CLEAR_CONSOLE;

    char* input = menu::get_str_field(max_len, field_name);
    int size = utils::utf_len(input);
    while(min_len > size || size > max_len) {
        std::cout << menu::CLEAR_CONSOLE;
        std::cout << "Некорректные данные! " << 
                     "Длина должна быть" << 
                     " от " << min_len << 
                     " до " << max_len << " символов.\n";

        delete[] input;
        input = menu::get_str_field(max_len, field_name);
        size = utils::utf_len(input);
    }

    registry::Trip* finded = registry::find(_ptr, field, input);
    registry::show_all(finded);
    system("pause");

    registry::del(finded);
    delete[] input;
}

char* menu::get_str_field(int max_len, const std::string& field_name) {
    std::cout << field_name << ": ";

    char last_char = '\0';
    char* input = new char[max_len + 1] {'\0'};
    for(int i = 0; i < max_len + 1; ++i) {
        char ch;
        std::cin.get(ch);
        // Если ввели 'ё'
        if(ch == -111 && last_char == -47) {
            input[i-1] = -48;
            input[i] = -75;
        }
        // Если ввели 'Ё'
        else if(ch == -127 && last_char == -48) {
            input[i] = -107;
        }
        else if(ch == '\n') {
            break;
        }
        // Если длина ввода получилась больше max_len, то добираемся до '\n'
        else if(i == max_len) {
            while(input[i] != '\n') {
                std::cin.get(input[i]);
            }
            break;
        }
        else {
            last_char = ch;
            input[i] = ch;
        }
    }

    return input;
}

date::Date* menu::get_date_field(const std::string& field_name) {
    char* input = menu::get_str_field(10, field_name);
    
    int len = 0;
    int days = utils::str2num(input) / 100'000'000;
    len += 3;
    int months = utils::str2num(input + len) / 100'000;
    len += 3;
    int years = utils::str2num(input + len);

    date::Date* input_date = new date::Date{
        static_cast<unsigned short>(days), 
        static_cast<unsigned short>(months), 
        static_cast<unsigned short>(years)
    };

    return input_date;
}

double menu::get_daylies(const std::string& field_name) {
    char* str_input = menu::get_str_field(16, field_name);

    double input = utils::str2Dnum(str_input);
    return input;
}