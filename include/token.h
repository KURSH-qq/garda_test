#pragma once
#include <string>
#include <memory>
#include <variant>

enum class TokenType {
    NUMBER,
    OPERATOR,
    LEFT_PAREN,
    RIGHT_PAREN,
    UNAR,
    END
};

enum class OperatorType {
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE
};

class Token {
public:
    virtual ~Token() = default;
    virtual TokenType getType() const = 0;
    virtual std::string toString() const = 0;
};

class NumberToken : public Token {
private:
    double value;
    
public:
    explicit NumberToken(double val) : value(val) {}
    
    TokenType getType() const override { return TokenType::NUMBER; }
    std::string toString() const override { return std::to_string(value); }
    
    double getValue() const { return value; }
};

class OperatorToken : public Token {
private:
    OperatorType op;
    int precedence;
    bool isLeftAssociative;
    
public:
    explicit OperatorToken(OperatorType opType);
    
    TokenType getType() const override { return TokenType::OPERATOR; }
    std::string toString() const override;
    
    OperatorType getOperator() const { return op; }
    int getPrecedence() const { return precedence; }
    bool getIsLeftAssociative() const { return isLeftAssociative; }
    
    double apply(double left, double right) const;
};

class ParenToken : public Token {
private:
    bool isLeft;
    
public:
    explicit ParenToken(bool left) : isLeft(left) {}
    
    TokenType getType() const override { 
        return isLeft ? TokenType::LEFT_PAREN : TokenType::RIGHT_PAREN; 
    }
    
    std::string toString() const override { 
        return isLeft ? "(" : ")"; 
    }
    
    bool isLeftParen() const { return isLeft; }
};

class UnaryOperatorToken : public Token {
private:
    OperatorType op;
    
public:
    explicit UnaryOperatorToken(OperatorType opType) : op(opType) {}
    
    TokenType getType() const override { return TokenType::UNAR; }
    std::string toString() const override {
        return (op == OperatorType::MINUS) ? "u-" : "u+";
    }
    
    OperatorType getOperator() const { return op; }
    double apply(double value) const {
        return (op == OperatorType::MINUS) ? -value : value;
    }
};