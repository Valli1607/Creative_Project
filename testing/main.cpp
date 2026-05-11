//
// Created by ritias on 24.04.2026.
//
#include "Lit.h"
#include<fstream>
#include<clocale>
#include<string>
#include <windows.h>
int main() {       
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "ru");
    Library l("C:/Users/tanta/OneDrive/Desktop/Gitt/Git/ITproject/testing/parsed_batch1.jsonl");
    for (int i = 0; i < 10; i++) {
        std::cout << l[i] << std::endl;
    }
    std::cout << l.size() << std::endl;
    return 0;
}