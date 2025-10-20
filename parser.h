#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <string>
#include "lexer.h"

class Parser {
    std::vector<Token> tokens;
    size_t pos;

    Token peek();
    Token get();
    bool match(const std::string& value);

    void program();
    void declaration();
    void statement();
    void expression();
    void factor();
    void term();

public:
    Parser(const std::vector<Token>& t);
    void parse();
};

#endif
