#include "ExpressionCompiler.h"
#include <stack>
#include <string>
#include <cctype>
#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>

using namespace std;

namespace {
    int tempVarCount = 1;

    int precedence(const string& op) {
        if(op == "*" || op == "/") return 2;
        if(op == "+" || op == "-") return 1;
        return 0;
    }

    bool isOperator(const string& token) {
        return token == "+" || token == "-" || token == "*" || token == "/";
    }

}

vector<string> ExpressionCompiler::tokenize(const string& expr) {
    vector<string> tokens;
    string token = "";

    for(size_t i = 0; i < expr.length(); ++i) {
        char ch = expr[i];

        if(isspace(ch)) continue;

        if(isdigit(ch) || ch == '.') {
            token += ch;
        } else if(isalpha(ch)) {
            token += ch;
        } else {
            if(!token.empty()) {
                tokens.push_back(token);
                token = "";
            }

            if(ch == '(' || ch == ')' || isOperator(string(1, ch))) {
                tokens.push_back(string(1, ch));
            } else {
                cerr << "Invalid character: " << ch << "\n";
                exit(1);
            }
        }
    }

    if(!token.empty()) {
        tokens.push_back(token);
    }

    return tokens;
}

string ExpressionCompiler::infixToPostfix(const vector<string>& tokens) {
    stack<string> opStack;
    string postfix = "";

    for(const string& token : tokens) {
        if(isOperator(token)) {
            while(!opStack.empty() && precedence(token) <= precedence(opStack.top())) {
                postfix += opStack.top() + " ";
                opStack.pop();
            }
            opStack.push(token);
        } else if(token == "(") {
            opStack.push(token);
        } else if(token == ")") {
            while(!opStack.empty() && opStack.top() != "(") {
                postfix += opStack.top() + " ";
                opStack.pop();
            }
            if(!opStack.empty()) opStack.pop();
        } else {
            postfix += token + " ";
        }
    }

    while(!opStack.empty()) {
        postfix += opStack.top() + " ";
        opStack.pop();
    }

    return postfix;
}

string ExpressionCompiler::generateAssembly(const string& postfix, const string& targetVar) {
    stack<string> stk;
    string asmCode = "";
    istringstream iss(postfix);
    string token;

    while(iss >> token) {
        if(isOperator(token)) {
            if(stk.size() < 2) {
                cerr << "Invalid postfix expression.\n";
                exit(1);
            }

            string op2 = stk.top(); stk.pop();
            string op1 = stk.top(); stk.pop();
            string temp = "t" + to_string(tempVarCount++);

            asmCode += "LOAD " + op1 + "\n";
            if(token == "+") asmCode += "ADD " + op2 + "\n";
            else if(token == "-") asmCode += "SUB " + op2 + "\n";
            else if(token == "*") asmCode += "MUL " + op2 + "\n";
            else if(token == "/") asmCode += "DIV " + op2 + "\n";

            asmCode += "STORE " + temp + "\n";
            stk.push(temp);
        } else {
            stk.push(token);
        }
    }

    if(stk.empty()) {
        cerr << "Postfix evaluation failed.\n";
        exit(1);
    }

    asmCode += "STORE " + targetVar + "\n";
    return asmCode;
}
