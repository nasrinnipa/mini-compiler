#include "parser.h"
#include <iostream>

Parser::Parser(const std::vector<Token>& t) : tokens(t), pos(0) {}

Token Parser::peek() {
    if (pos < tokens.size()) return tokens[pos];
    return {END_OF_FILE, "EOF"};
}

Token Parser::get() {
    if (pos < tokens.size()) return tokens[pos++];
    return {END_OF_FILE, "EOF"};
}

bool Parser::match(const std::string& value) {
    if (peek().value == value) {
        pos++;
        return true;
    }
    return false;
}

void Parser::parse() {
    try {
        program();
        std::cout << "\n--- PARSER: Syntax is valid ---\n";
    } catch (const std::string& err) {
        std::cerr << "\n[Syntax Error] " << err << "\n";
    }
}

void Parser::program() {
    if (match("int") && match("main") && match("(") && match(")") && match("{")) {
        while (peek().value != "}" && peek().type != END_OF_FILE) {
            declaration();
        }
        if (!match("}"))
            throw std::string("Missing closing brace '}'");
    } else {
        throw std::string("Expected 'int main() { ... }' structure");
    }
}

void Parser::declaration() {
    if (match("int")) {
        if (peek().type == IDENTIFIER) get();
        if (match("=")) {
            expression();
        }
        if (!match(";")) throw std::string("Missing ';' after declaration");
    } else {
        statement();
    }
}

void Parser::statement() {
    if (match("if")) {
        if (!match("(")) throw std::string("Missing '(' after if");
        expression();
        if (!match(")")) throw std::string("Missing ')' after if condition");
        if (!match("{")) throw std::string("Missing '{' after if");
        while (peek().value != "}") declaration();
        if (!match("}")) throw std::string("Missing '}' after if block");
    } else if (match("while")) {
        if (!match("(")) throw std::string("Missing '(' after while");
        expression();
        if (!match(")")) throw std::string("Missing ')' after while condition");
        if (!match("{")) throw std::string("Missing '{' after while");
        while (peek().value != "}") declaration();
        if (!match("}")) throw std::string("Missing '}' after while block");
    } else if (match("print")) {
        if (!match("(")) throw std::string("Missing '(' after print");
        expression();
        if (!match(")")) throw std::string("Missing ')' after print");
        if (!match(";")) throw std::string("Missing ';' after print()");
    } else if (peek().type == IDENTIFIER) {
        get();
        if (match("=")) {
            expression();
            if (!match(";")) throw std::string("Missing ';' after assignment");
        } else {
            throw std::string("Invalid statement");
        }
    } else {
        throw std::string("Unexpected token: " + peek().value);
    }
}

void Parser::expression() {
    term();
    while (peek().value == "+" || peek().value == "-") {
        get();
        term();
    }
}

void Parser::term() {
    factor();
    while (peek().value == "*" || peek().value == "/") {
        get();
        factor();
    }
}

void Parser::factor() {
    if (peek().type == IDENTIFIER || peek().type == NUMBER) {
        get();
    } else if (match("(")) {
        expression();
        if (!match(")")) throw std::string("Missing ')' in expression");
    } else {
        throw std::string("Unexpected token in expression: " + peek().value);
    }
}
