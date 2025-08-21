#include <iostream>
#include <string>
#include <algorithm>
#include "ExpressionCompiler.h"

using namespace std;

int main() {
    ExpressionCompiler compiler;
    string fullExpr;

    cout <<"========================================\n";
    cout << "Mini Assembly Code Generator-\n";
    cout <<"With Postfix notation\n";
    cout <<"========================================\n\n";
    cout << "Enter assignment expressions. Type 'exit' to quit.\n\n";

    while(true) {
        cout << ">> ";
        getline(cin, fullExpr);
        if(fullExpr == "exit") break;

        size_t eqPos = fullExpr.find('=');
        if(eqPos == string::npos || eqPos == 0 || eqPos == fullExpr.length() - 1) {
            cout << "Invalid assignment expression.\n";
            continue;
        }

        string targetVar = fullExpr.substr(0, eqPos);
        string expr = fullExpr.substr(eqPos + 1);

        targetVar.erase(remove_if(targetVar.begin(), targetVar.end(), ::isspace), targetVar.end());

        vector<string> tokens = compiler.tokenize(expr);
        string postfix = compiler.infixToPostfix(tokens);
        cout << "Postfix: " << postfix << "\n" << "\n";

        string asmCode = compiler.generateAssembly(postfix, targetVar);
        cout << "Generated Assembly Code:\n" << asmCode << "\n";
    }

    return 0;
}
