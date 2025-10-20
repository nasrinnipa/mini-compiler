#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

enum TokenType {
    KEYWORD, IDENTIFIER, NUMBER, SYMBOL, OPERATOR, END_OF_FILE, UNKNOWN
};

struct Token {
    TokenType type;
    std::string value;
};

std::vector<Token> tokenize(const std::string& code);

#endif
