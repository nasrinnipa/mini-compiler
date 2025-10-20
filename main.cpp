#include <iostream>
#include <fstream>
#include "lexer.h"
#include "symbol_table.h"
#include "parser.h"
#include "icg.h"
#include "machine_code.h"

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Error opening input file.\n";
        return 1;
    }

    std::string code((std::istreambuf_iterator<char>(file)),
                     std::istreambuf_iterator<char>());

    std::cout << "=== MINI COMPILER ===\n";

    // Lexical Analysis
    auto tokens = tokenize(code);
    std::cout << "\n--- TOKENS ---\n";
    for (auto &t : tokens) {
        std::cout << t.value << " (" << t.type << ")\n";
    }

    // Syntax Analysis
    Parser parser(tokens);
    parser.parse();

    // Symbol Table
    SymbolTable sym;
    for (auto &t : tokens)
        if (t.type == IDENTIFIER)
            sym.insert(t.value, "int");
    sym.display();

    // Intermediate Code
    auto icg = generateICG(tokens);
    displayICG(icg);

    // Machine Code
    generateMachineCode(icg);

    std::cout << "\nCompilation completed successfully.\n";
    system("pause");
    return 0;
}
