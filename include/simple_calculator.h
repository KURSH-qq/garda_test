#pragma once

#include "token.h"
#include <vector>
#include <memory>
#include <stack>
#include <string>

class RPNCalculator {
private:
    static bool isOperator(const std::unique_ptr<Token>& token);
    static bool isNumber(const std::unique_ptr<Token>& token);
    static bool isUnaryOperator(const std::unique_ptr<Token>& token);
    
public:
    static std::vector<std::unique_ptr<Token>> 
    toRPN(const std::vector<std::unique_ptr<Token>>& tokens);
    
    static std::string evaluateRPN(const std::vector<std::unique_ptr<Token>>& rpnTokens);
    
    static double evaluateExpression(const std::string& expression);
};