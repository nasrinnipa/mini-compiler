#include "machine_code.h"
#include <iostream>

void generateMachineCode(const std::vector<Quad>& icg) {
    std::cout << "\n--- GENERATED MACHINE CODE ---\n";
    int reg = 1;
    for (auto &q : icg) {
        if (!q.arg2.empty()) {
            std::cout << "MOV R" << reg << ", " << q.arg1 << "\n";
            std::cout << q.op << " R" << reg << ", " << q.arg2 << "\n";
            std::cout << "MOV " << q.result << ", R" << reg << "\n";
        } else {
            std::cout << "MOV " << q.result << ", " << q.arg1 << "\n";
        }
        reg++;
    }
}
