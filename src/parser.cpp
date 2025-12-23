#include "../include/parser.h"
#include <stdexcept>
#include <cctype>

Parser::Parser(const std::string& expr) 
    : expression(expr), position(0) {}

void Parser::skipWhitespace() {
    while (position < expression.length() && std::isspace(expression[position])) {
        position++;
    }
}

char Parser::peek() const {
    if (position >= expression.length()) return '\0';
    return expression[position];
}

char Parser::advance() {
    if (position >= expression.length()) return '\0';
    return expression[position++];
}

bool Parser::isDigit(char c) const {
    return std::isdigit(c) || c == '.';
}

bool Parser::isOperator(char c) const {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

std::unique_ptr<Token> Parser::parseNumber() {
    std::string numberStr;
    bool hasDecimal = false;
    
    while (position < expression.length() && 
           (std::isdigit(expression[position]) || expression[position] == '.')) {
        
        if (expression[position] == '.') {
            if (hasDecimal) {
                throw std::runtime_error("Invalid number: multiple decimal points");
            }
            hasDecimal = true;
        }
        
        numberStr += advance();
    }
    
    try {
        double value = std::stod(numberStr);
        return std::make_unique<NumberToken>(value);
    } catch (...) {
        throw std::runtime_error("Invalid number: " + numberStr);
    }
}

std::unique_ptr<Token> Parser::parseOperator() {
    char opChar = advance();
    OperatorType opType;
    
    switch (opChar) {
        case '+': opType = OperatorType::PLUS; break;
        case '-': opType = OperatorType::MINUS; break;
        case '*': opType = OperatorType::MULTIPLY; break;
        case '/': opType = OperatorType::DIVIDE; break;
        default: throw std::runtime_error("Unknown operator");
    }
    
    return std::make_unique<OperatorToken>(opType);
}

std::unique_ptr<Token> Parser::parseParen() {
    char paren = advance();
    if (paren == '(') {
        return std::make_unique<ParenToken>(true);
    } else if (paren == ')') {
        return std::make_unique<ParenToken>(false);
    }
    throw std::runtime_error("Expected parenthesis");
}

std::vector<std::unique_ptr<Token>> Parser::parse() {
    std::vector<std::unique_ptr<Token>> tokens;
    bool expectOperand = true;
    
    while (position < expression.length()) {
        skipWhitespace();
        
        if (position >= expression.length()) break;
        
        char current = peek();
        
        if (isDigit(current)) {
            tokens.push_back(parseNumber());
            expectOperand = false;
        } 
        else if (current == '-' && expectOperand) {
            advance();
            skipWhitespace();
            
            if (peek() == '(') {
                tokens.push_back(std::make_unique<UnaryOperatorToken>(OperatorType::MINUS));
                tokens.push_back(parseParen());
            } else if (isDigit(peek())) {
                std::string numberStr = "-";
                while (position < expression.length() && 
                       (std::isdigit(expression[position]) || expression[position] == '.')) {
                    numberStr += advance();
                }
                
                double value = std::stod(numberStr);
                tokens.push_back(std::make_unique<NumberToken>(value));
                expectOperand = false;
            } else {
                throw std::runtime_error("Expected number or '(' after unary minus");
            }
        }
        else if (isOperator(current) && !expectOperand) {
            tokens.push_back(parseOperator());
            expectOperand = true;
        } 
        else if (current == '(') {
            tokens.push_back(parseParen());
        } 
        else if (current == ')') {
            tokens.push_back(parseParen());
        }
        else {
            throw std::runtime_error("Unexpected character: " + std::string(1, current));
        }
    }
    
    return tokens;
}