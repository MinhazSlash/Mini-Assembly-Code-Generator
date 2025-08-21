#ifndef EXPRESSION_COMPILER_H
#define EXPRESSION_COMPILER_H

#include <string>
#include <vector>

class ExpressionCompiler {
public:
    std::vector<std::string> tokenize(const std::string& expr);
    std::string infixToPostfix(const std::vector<std::string>& tokens);
    std::string generateAssembly(const std::string& postfix, const std::string& targetVar);
};

#endif
