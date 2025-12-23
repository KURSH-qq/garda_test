#include "../include/token.h"
#include <stdexcept>

OperatorToken::OperatorToken(OperatorType opType) : op(opType) {
    switch (op) {
        case OperatorType::PLUS:
        case OperatorType::MINUS:
            precedence = 1;
            isLeftAssociative = true;
            break;
        case OperatorType::MULTIPLY:
        case OperatorType::DIVIDE:
            precedence = 2;
            isLeftAssociative = true;
            break;
    }
}

std::string OperatorToken::toString() const {
    switch (op) {
        case OperatorType::PLUS: return "+";
        case OperatorType::MINUS: return "-";
        case OperatorType::MULTIPLY: return "*";
        case OperatorType::DIVIDE: return "/";
        default: return "?";
    }
}

double OperatorToken::apply(double left, double right) const {
    switch (op) {
        case OperatorType::PLUS:
            return left + right;
        case OperatorType::MINUS:
            return left - right;
        case OperatorType::MULTIPLY:
            return left * right;
        case OperatorType::DIVIDE:
            if (right == 0) {
                throw std::runtime_error("Division by zero");
            }
            return left / right;
        default:
            throw std::runtime_error("Unknown operator");
    }
}