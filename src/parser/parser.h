#pragma once
#include <vector>
#include "../lexer/token.h"
#include "../ast/ast.h"

using namespace std;

class Parser {
private:
    vector<Token> tokens;
    int pos;

    Token currentToken();

    unique_ptr<Expr> parseExpression();
    unique_ptr<Expr> parseTerm();
    unique_ptr<Expr> parseFactor();

public:
    Parser(const vector<Token>& tokens);
    vector<unique_ptr<Stmt>> parse();

    vector<unique_ptr<Stmt>> parseBlock();
    unique_ptr<Stmt> parseStatement();
};