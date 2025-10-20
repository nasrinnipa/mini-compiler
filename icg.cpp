#include "icg.h"
#include <iostream>

std::vector<Quad> generateICG(const std::vector<Token>& tokens) {
    std::vector<Quad> icg;
    for (size_t i = 0; i < tokens.size(); i++) {
        if (tokens[i].type == IDENTIFIER && tokens[i + 1].value == "=") {
            Quad q;
            q.result = tokens[i].value;
            q.op = tokens[i + 2].value; // simplified
            if (tokens[i + 3].type == OPERATOR) {
                q.arg1 = tokens[i + 2].value;
                q.op = tokens[i + 3].value;
                q.arg2 = tokens[i + 4].value;
            } else {
                q.arg1 = tokens[i + 2].value;
                q.arg2 = "";
            }
            icg.push_back(q);
        }
    }
    return icg;
}

void displayICG(const std::vector<Quad>& icg) {
    std::cout << "\n--- INTERMEDIATE CODE (3-Address) ---\n";
    for (auto &q : icg) {
        std::cout << q.result << " = " << q.arg1;
        if (!q.arg2.empty()) std::cout << " " << q.op << " " << q.arg2;
        std::cout << "\n";
    }
}
