//
// Created by ritias on 24.04.2026.
//
#include "Lit.h"
#include<fstream>
int main() {
    Library l;
    l.loadFile("C:/Users/tanta/OneDrive/Desktop/Gitt/Git/ITproject/testing/out/build/x64-Debug/Testing/parsed_batch.jsonl");
    std::cout << l.size() << std::endl;
    return 0;
}