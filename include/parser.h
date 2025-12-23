#pragma once

#include "token.h"
#include <vector>
#include <memory>
#include <string>


class Parser {
private:
    std::string expression;
    size_t position;
    
    void skipWhitespace();
    char peek() const;
    char advance();
    bool isDigit(char c) const;
    bool isOperator(char c) const;
    
    std::unique_ptr<Token> parseNumber();
    std::unique_ptr<Token> parseOperator();
    std::unique_ptr<Token> parseParen();
    
public:
    explicit Parser(const std::string& expr);
    
    std::vector<std::unique_ptr<Token>> parse();
};