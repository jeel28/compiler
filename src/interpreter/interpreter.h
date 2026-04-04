#pragma once
#include <unordered_map>
#include <vector>
#include "../ast/ast.h"

using namespace std;

class Interpreter {
private:
    unordered_map<string, int> variables;

    int evaluateExpr(Expr* expr);

public:
    void execute(vector<unique_ptr<Stmt>>& statements);
};