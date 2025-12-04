#include "registry.h"

#include <iostream>
#include <string>

#include "utils.h"

registry::Trip* registry::add_trip(registry::Trip*& head, const registry::Trip& data) {
    int size = data.name.size();
    if(registry::MIN_NAME_LEN > size || size > registry::MAX_NAME_LEN) {
        std::cerr << "'name' должен содержать от " << registry::MIN_NAME_LEN << 
                     " до " << registry::MAX_NAME_LEN << " символов, " << 
                     "однако длина 'name' равна " << size <<"\n";
        return nullptr;
    }
    else if(registry::MIN_YEAR > data.departure_date.years || data.departure_date.years > registry::MAX_YEAR) {
        std::cerr << "Поле 'years' у 'departure_date' должен быть в диапазоне от " << registry::MIN_YEAR << 
                     " до " << registry::MAX_YEAR << ", " << 
                     "однако 'years' равен " << data.departure_date.years << "!\n";
        return nullptr;
    }
    else if(registry::MIN_YEAR > data.return_date.years || data.return_date.years > registry::MAX_YEAR) {
        std::cerr << "Поле 'years' у 'return_date' должен быть в диапазоне от " << registry::MIN_YEAR << 
                     " до " << registry::MAX_YEAR << ", " << 
                     "однако 'years' равен " << data.return_date.years << "!\n";
        return nullptr;
    }
    else if(
        (registry::MIN_DAYLIES - utils::ERR_RATE) > data.daylies || 
        data.daylies > (registry::MAX_DAYLIES + utils::ERR_RATE)
    ) {
        std::cerr << "'daylies' должен быть в диапазоне от " << registry::MIN_DAYLIES << 
                     " до " << registry::MAX_DAYLIES << ", " << 
                     "однако 'daylies' равен " << data.daylies << "!\n";
        return nullptr;
    }

    registry::Trip* new_trip = new Trip{data};
    new_trip->next = nullptr;

    if(head == nullptr) {
        head = new_trip;
        return new_trip;
    }
    
    registry::Trip* current = head;
    while(current->next != nullptr) {
        current = current->next;
    }
    current->next = new_trip;

    return new_trip;
}

registry::Trip* registry::add_trip(
    registry::Trip*& head,

    const std::string& name,
    const std::string& destination,
    const std::string& purpose,

    const date::Date& departure_date,
    const date::Date& return_date,

    double daylies
) {
    registry::Trip data {
        name,
        destination,
        purpose,
        departure_date,
        return_date,
        daylies
    };

    registry::Trip* trip_ptr = registry::add_trip(head, data);
    return trip_ptr;
}

void registry::del(registry::Trip*& head) {
    registry::Trip* current = head;
    while(current != nullptr) {
        registry::Trip* next = current->next;
        delete current;
        current = next;
    }
    
    head = nullptr;
}

void registry::table_row(const std::string* fields, const int* widths) {
    if(fields == nullptr) {
        return;
    }

    for(int i = 0; fields[i] != "\n"; ++i) {
        std::cout << fields[i];
        int delta = widths[i] - utils::utf_len(fields[i]);
        if(delta > 0) {
            std::string filling(delta, ' ');
            std::cout << filling;
        }

        if(fields[i + 1] != "\n") {
            std::cout << " | ";
        }
    }
    std::cout << "\n";
}

void registry::fill_filds(std::string* fields, const registry::Trip& trip) {
    if(fields == nullptr) {
        return;
    }

    fields[0] = trip.name;
    fields[1] = trip.destination;
    fields[2] = trip.purpose;
    fields[3] = date::date_str(trip.departure_date);
    fields[4] = date::date_str(trip.return_date);
    fields[5] = utils::num2str(trip.daylies);
}

// Сортировка односвязного списка пузырьком (Bubble sort) - O(n^2)
void registry::sort(registry::Trip*& _ptr, short field, bool reverse) {
    using namespace sort_fields;

    if(_ptr == nullptr) {
        return;
    }
    else if(_ptr->next == nullptr) {
        return;
    }
    
    bool swapped;
    do {
        swapped = false;
        // Указатель на указатель
        registry::Trip** ptr = &_ptr;
        
        while(*ptr != nullptr && (*ptr)->next != nullptr) {
            registry::Trip* current = *ptr;
            registry::Trip* next = current->next;
            
            long long value = 0;
            long long next_value = 0;
            bool condition = false;
            
            switch(field) {
                case NAME: {
                    condition = (
                        (current->name > next->name && !reverse) || 
                        (current->name < next->name && reverse)
                    );
                    break;
                }
                case DEPARTURE_DATE: {
                    value = utils::date_sum(current->departure_date);
                    next_value = utils::date_sum(next->departure_date);
                    condition = (
                        (value > next_value && !reverse) || 
                        (value < next_value && reverse)
                    );
                    break;
                }
                case RETURN_DATE: {
                    value = utils::date_sum(current->return_date);
                    next_value = utils::date_sum(next->return_date);
                    condition = (
                        (value > next_value && !reverse) || 
                        (value < next_value && reverse)
                    );
                    break;
                }
                case DAYLIES: {
                    condition = (
                        (current->daylies > next->daylies && !reverse) || 
                        (current->daylies < next->daylies && reverse)
                    );
                    break;
                }
            }

            if(condition) {
                // Меняем узлы местами
                current->next = next->next;
                next->next = current;
                *ptr = next;
                swapped = true;
                
                // Продолжаем со следующей пары
                ptr = &(next->next);
            } 
            else {
                // Переходим к следующей паре
                ptr = &(current->next);
            }
        }
    } while(swapped);
}

bool registry::is_valid_fio(const std::string& fio, int min_len, int max_len) {
    int len = utils::utf_len(fio);
    if(min_len > len || len > max_len) {
        return false;
    }

    int space_count = 0;
    for(char ch : fio) {
        if(isdigit(ch)) {
            return false;
        }
        space_count += static_cast<int>(ch == ' ');
    }

    return (space_count == 2);
}

bool registry::is_valid_date(const date::Date& date, int min_year, int max_year) {
    bool is_valid = (
        (1 <= date.days && date.days <= 31) &&
        (1 <= date.months && date.months <= 12) &&
        (min_year <= date.years && date.years <= max_year)
    );

    return is_valid;
}

int registry::date_comprassion(const date::Date& first, const date::Date& second) {
    int first_sum = utils::date_sum(first);
    int second_sum = utils::date_sum(second);

    int result = first_sum - second_sum;
    return result;
}

registry::Trip* registry::find(registry::Trip* _ptr, short str_field, const std::string& criteria) {
    using namespace sort_fields;

    int count = 0;
    registry::Trip* finded = nullptr;

    registry::Trip* current = _ptr;
    while(current != nullptr) {
        bool condition;
        switch(str_field) {
            case NAME: {
                condition = (criteria == current->name);
                break;
            }
            case DESTINATION: {
                condition = (criteria == current->destination);
                break;
            }
            case PURPOSE: {
                condition = (criteria == current->purpose);
                break;
            }
        }

        if(condition) {
            registry::add_trip(finded, *current);
        }

        current = current->next;
        ++count;
    }

    std::cout << "Пройдено " << count << " узлов.\n";
    return finded;
}

registry::Trip* registry::find(registry::Trip* _ptr, short data_field, const date::Date& criteria) {
    using namespace sort_fields;
    
    int count = 0;
    registry::Trip* finded = nullptr;

    registry::Trip* current = _ptr;
    while(current != nullptr) {
        int criteria_sum = utils::date_sum(criteria);
        int date_sum = 0;
        switch(data_field) {
            case DEPARTURE_DATE: {
                date_sum = utils::date_sum(current->departure_date);
                break;
            }
            case RETURN_DATE: {
                date_sum = utils::date_sum(current->return_date);
                break;
            }
        }

        bool condition = (criteria_sum == date_sum);
        if(condition) {
            registry::add_trip(finded, *current);
        }

        current = current->next;
        ++count;
    }

    std::cout << "Пройдено " << count << " узлов.\n";
    return finded;
}

void registry::show_all(registry::Trip* data) {
    int* widths = new int[] {
        registry::FIO_COLUMN_WIDTH,
        registry::DESTINATION_COLUMN_WIDTH,
        registry::PURPOSE_COLUMN_WIDTH,
        registry::DEPARTURE_DATE_COLUMN_WIDTH,
        registry::RETURN_DATE_COLUMN_WIDTH,
        registry::DAYLIES_COLUMN_WIDTH,
        0
    };

    // Вывод заголовка
    std::string* fields = new std::string[] {
        "ФИО",
        "Место назначения",
        "Цель поездки",
        "Дата выезда",
        "Дата возвращения",
        "Суточные",
        "\n"
    };
    registry::table_row(fields, widths);

    // Вывод элементов
    const registry::Trip* current = data;
    while(current != nullptr) {
        registry::fill_filds(fields, *current);
        table_row(fields, widths);

        current = current->next;
    }

    delete[] widths;
    delete[] fields;
}