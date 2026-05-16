//
// Created by ritias on 24.04.2026.
//
#include "Lit.h"
#include <fstream>
#include <clocale>
#include <string>
#include <windows.h>
int main() {    
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");
    Library l;
    for (int i = 0; i < 10; i++) {
        std::cout << l[i] << std::endl;
    }
    std::cout<<std::endl;
    std::cout << l.size() << std::endl;
    return 0;
}
