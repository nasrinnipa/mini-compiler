#include "symbol_table.h"
#include <iostream>

void SymbolTable::insert(const std::string &name, const std::string &type) {
    if (!exists(name))
        table[name] = {name, type, 0};
}

bool SymbolTable::exists(const std::string &name) {
    return table.find(name) != table.end();
}

void SymbolTable::display() {
    std::cout << "\n--- SYMBOL TABLE ---\n";
    for (auto &p : table) {
        std::cout << "Name: " << p.second.name << ", Type: " << p.second.type << "\n";
    }
}
