#include "../include/simple_calculator.h"
#include "../include/parser.h"
#include <stdexcept>
#include <stack>
#include <queue>

bool RPNCalculator::isOperator(const std::unique_ptr<Token>& token) {
    return token->getType() == TokenType::OPERATOR;
}

bool RPNCalculator::isNumber(const std::unique_ptr<Token>& token) {
    return token->getType() == TokenType::NUMBER;
}

bool RPNCalculator::isUnaryOperator(const std::unique_ptr<Token>& token) {
    return token->getType() == TokenType::UNAR;
}

std::vector<std::unique_ptr<Token>> 
RPNCalculator::toRPN(const std::vector<std::unique_ptr<Token>>& tokens) {
    std::vector<std::unique_ptr<Token>> output;
    std::stack<std::unique_ptr<Token>> operatorStack;
    
    for (const auto& token : tokens) {
        switch (token->getType()) {
            case TokenType::NUMBER:
                output.push_back(std::make_unique<NumberToken>(
                    dynamic_cast<NumberToken*>(token.get())->getValue()
                ));
                break;
                
            case TokenType::OPERATOR: {
                auto* opToken = dynamic_cast<OperatorToken*>(token.get());
                
                while (!operatorStack.empty()) {
                    auto* topToken = operatorStack.top().get();
                    
                    if (topToken->getType() != TokenType::OPERATOR && 
                        topToken->getType() != TokenType::UNAR) {
                        break;
                    }
                    
                    if (topToken->getType() == TokenType::UNAR) {
                        output.push_back(std::move(operatorStack.top()));
                        operatorStack.pop();
                        continue;
                    }
                    
                    auto* topOp = dynamic_cast<OperatorToken*>(topToken);
                    
                    if ((topOp->getIsLeftAssociative() && 
                         topOp->getPrecedence() >= opToken->getPrecedence()) ||
                        (!topOp->getIsLeftAssociative() && 
                         topOp->getPrecedence() > opToken->getPrecedence())) {
                        
                        output.push_back(std::make_unique<OperatorToken>(topOp->getOperator()));
                        operatorStack.pop();
                    } else {
                        break;
                    }
                }
                
                operatorStack.push(std::make_unique<OperatorToken>(opToken->getOperator()));
                break;
            }
                
            case TokenType::UNAR: {
                auto* unaryToken = dynamic_cast<UnaryOperatorToken*>(token.get());
                operatorStack.push(std::make_unique<UnaryOperatorToken>(unaryToken->getOperator()));
                break;
            }
                
            case TokenType::LEFT_PAREN:
                operatorStack.push(std::make_unique<ParenToken>(true));
                break;
                
            case TokenType::RIGHT_PAREN:
                while (!operatorStack.empty() && 
                       operatorStack.top()->getType() != TokenType::LEFT_PAREN) {
                    output.push_back(std::move(operatorStack.top()));
                    operatorStack.pop();
                }
                
                if (operatorStack.empty()) {
                    throw std::runtime_error("Mismatched parentheses");
                }
                
                operatorStack.pop();

                if (!operatorStack.empty() && 
                    operatorStack.top()->getType() == TokenType::UNAR) {
                    output.push_back(std::move(operatorStack.top()));
                    operatorStack.pop();
                }
                break;
                
            default:
                throw std::runtime_error("Unexpected token type in RPN conversion");
        }
    }
    
    while (!operatorStack.empty()) {
        if (operatorStack.top()->getType() == TokenType::LEFT_PAREN) {
            throw std::runtime_error("Mismatched parentheses");
        }
        
        output.push_back(std::move(operatorStack.top()));
        operatorStack.pop();
    }
    
    return output;
}

double RPNCalculator::evaluateRPN(const std::vector<std::unique_ptr<Token>>& rpnTokens) {
    std::stack<double> values;
    
    for (const auto& token : rpnTokens) {
        if (isNumber(token)) {
            auto* numToken = dynamic_cast<NumberToken*>(token.get());
            values.push(numToken->getValue());
        } 
        else if (isOperator(token)) {
            if (values.size() < 2) {
                throw std::runtime_error("Invalid expression: not enough operands for binary operator");
            }
            
            double right = values.top(); values.pop();
            double left = values.top(); values.pop();
            
            auto* opToken = dynamic_cast<OperatorToken*>(token.get());
            double result = opToken->apply(left, right);
            
            values.push(result);
        }
        else if (isUnaryOperator(token)) {
            if (values.empty()) {
                throw std::runtime_error("Invalid expression: no operand for unary operator");
            }
            
            double value = values.top(); values.pop();
            auto* unaryToken = dynamic_cast<UnaryOperatorToken*>(token.get());
            double result = unaryToken->apply(value);
            
            values.push(result);
        }
        else {
            throw std::runtime_error("Unexpected token in RPN evaluation");
        }
    }
    
    if (values.size() != 1) {
        throw std::runtime_error("Invalid expression: too many values left");
    }
    
    return values.top();
}

double RPNCalculator::evaluateExpression(const std::string& expression) {
    Parser parser(expression);
    auto tokens = parser.parse();
    auto rpnTokens = toRPN(tokens);
    return evaluateRPN(rpnTokens);
}