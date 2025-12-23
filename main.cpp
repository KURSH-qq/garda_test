#include <iostream>
#include "../include/parser.h"
#include "simple_calculator.h"

int main() {

    while (true) {
        std::string expression;
        std::cout<<"Enter expression \n";
        std::cin>>expression;

        Parser parse(expression);
        auto tokens = parse.parse();
        auto rpnTokens = RPNCalculator::toRPN(tokens);

        std::cout<<RPNCalculator::evaluateRPN(rpnTokens)<<'\n';
    }
    return 0;
}