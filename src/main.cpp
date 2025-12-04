#include <windows.h>

#include "menu.h"

int main() {
    
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    menu::main_menu();
    
    return 0;
}