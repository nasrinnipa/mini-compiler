#include "lexer.h"
#include <cctype>
#include <iostream>

std::vector<std::string> keywords = {"int", "if", "else", "while", "print", "main"};

bool isKeyword(const std::string &s) {
    for (auto &k : keywords)
        if (k == s) return true;
    return false;
}

std::vector<Token> tokenize(const std::string &code) {
    std::vector<Token> tokens;
    std::string buffer;
    for (size_t i = 0; i < code.size();) {
        char c = code[i];

        if (isspace(c)) { i++; continue; }

        if (isalpha(c)) {
            buffer.clear();
            while (isalnum(code[i]) || code[i] == '_') {
                buffer += code[i++];
            }
            if (isKeyword(buffer))
                tokens.push_back({KEYWORD, buffer});
            else
                tokens.push_back({IDENTIFIER, buffer});
        } 
        else if (isdigit(c)) {
            buffer.clear();
            while (isdigit(code[i])) buffer += code[i++];
            tokens.push_back({NUMBER, buffer});
        } 
        else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '=' || c == '<' || c == '>') {
            std::string op(1, c);
            if ((c == '<' || c == '>') && code[i + 1] == '=') {
                op += code[++i];
            }
            tokens.push_back({OPERATOR, op});
            i++;
        } 
        else if (ispunct(c)) {
            tokens.push_back({SYMBOL, std::string(1, c)});
            i++;
        } 
        else {
            tokens.push_back({UNKNOWN, std::string(1, c)});
            i++;
        }
    }
    tokens.push_back({END_OF_FILE, "EOF"});
    return tokens;
}
