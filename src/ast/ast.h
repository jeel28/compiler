#pragma once
#include <string>
#include <memory>

using namespace std;

// Base class
class ASTNode {
public:
    virtual ~ASTNode() = default;
};

// Expression base
class Expr : public ASTNode {};

// Number node
class NumberExpr : public Expr {
public:
    int value;

    NumberExpr(int value) : value(value) {}
};

// Variable node
class VariableExpr : public Expr {
public:
    string name;

    VariableExpr(const string& name) : name(name) {}
};

// Binary operation
class BinaryExpr : public Expr {
public:
    unique_ptr<Expr> left;
    string op;
    unique_ptr<Expr> right;

    BinaryExpr(unique_ptr<Expr> left,
               string op,
               unique_ptr<Expr> right)
        : left(move(left)), op(op), right(move(right)) {}
};

// Statement base
class Stmt : public ASTNode {};

// Assignment
class AssignStmt : public Stmt {
public:
    string name;
    unique_ptr<Expr> value;

    AssignStmt(const string& name, unique_ptr<Expr> value)
        : name(name), value(move(value)) {}
};

// Print statement
class PrintStmt : public Stmt {
public:
    unique_ptr<Expr> expr;

    PrintStmt(unique_ptr<Expr> expr)
        : expr(move(expr)) {}
};

//if-else condition base
class IfStmt : public Stmt {
public:
    unique_ptr<Expr> condition;
    vector<unique_ptr<Stmt>> thenBranch;
    vector<unique_ptr<Stmt>> elseBranch;

    IfStmt(unique_ptr<Expr> condition,
           vector<unique_ptr<Stmt>> thenBranch,
           vector<unique_ptr<Stmt>> elseBranch)
        : condition(move(condition)),
          thenBranch(move(thenBranch)),
          elseBranch(move(elseBranch)) {}
};