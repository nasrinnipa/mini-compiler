#ifndef ICG_H
#define ICG_H

#include <string>
#include <vector>
#include "lexer.h"

struct Quad {
    std::string op, arg1, arg2, result;
};

std::vector<Quad> generateICG(const std::vector<Token>& tokens);
void displayICG(const std::vector<Quad>& icg);

#endif
