#include "interpreter.h"
#include <iostream>

using namespace std;

// Evaluate expressions
int Interpreter::evaluateExpr(Expr* expr) {

    // Number
    if (auto num = dynamic_cast<NumberExpr*>(expr)) {
        return num->value;
    }

    // Variable
    if (auto var = dynamic_cast<VariableExpr*>(expr)) {
        return variables[var->name];
    }

    // Binary
    if (auto bin = dynamic_cast<BinaryExpr*>(expr)) {
        int left = evaluateExpr(bin->left.get());
        int right = evaluateExpr(bin->right.get());

        if (bin->op == "+") return left + right;
        if (bin->op == "-") return left - right;
        if (bin->op == "*") return left * right;
        if (bin->op == "/") return left / right;
        
        if (bin->op == ">") return left > right;
        if (bin->op == "<") return left < right;
    }

    

    throw runtime_error("Unknown expression");
}

// Execute statements
void Interpreter::execute(vector<unique_ptr<Stmt>>& statements) {

    for (auto& stmt : statements) {

        // Assignment
        if (auto assign = dynamic_cast<AssignStmt*>(stmt.get())) {
            int value = evaluateExpr(assign->value.get());
            variables[assign->name] = value;
        }

        // Print
        else if (auto print = dynamic_cast<PrintStmt*>(stmt.get())) {
            int value = evaluateExpr(print->expr.get());
            cout << value << endl;
        }
        else if (auto ifstmt = dynamic_cast<IfStmt*>(stmt.get())) {

            int cond = evaluateExpr(ifstmt->condition.get());

            if (cond) {
                execute(ifstmt->thenBranch);
            } 
            else {
                execute(ifstmt->elseBranch);
            }
        }

        else {
            throw runtime_error("Unknown statement");
        }
    }
}