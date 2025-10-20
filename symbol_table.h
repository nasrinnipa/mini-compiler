#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <unordered_map>

struct Symbol {
    std::string name;
    std::string type;
    int value;
};

class SymbolTable {
    std::unordered_map<std::string, Symbol> table;
public:
    void insert(const std::string &name, const std::string &type);
    bool exists(const std::string &name);
    void display();
};

#endif
