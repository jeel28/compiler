#include "parser.h"
#include <stdexcept>

using namespace std;

Parser::Parser(const vector<Token>& tokens)
    : tokens(tokens), pos(0) {}

Token Parser::currentToken() {
    return tokens[pos];
}

// FACTOR
unique_ptr<Expr> Parser::parseFactor() {
    Token token = currentToken();

    if (token.type == TokenType::NUMBER) {
        pos++;
        return make_unique<NumberExpr>(stoi(token.value));
    }

    if (token.type == TokenType::IDENTIFIER) {
        pos++;
        return make_unique<VariableExpr>(token.value);
    }

    throw runtime_error("Invalid factor");
}

// TERM
unique_ptr<Expr> Parser::parseTerm() {
    auto left = parseFactor();

    while (currentToken().type == TokenType::STAR ||
           currentToken().type == TokenType::SLASH) {

        string op = currentToken().value;
        pos++;

        auto right = parseFactor();
        left = make_unique<BinaryExpr>(move(left), op, move(right));
    }

    return left;
}

// EXPRESSION
unique_ptr<Expr> Parser::parseExpression() {
    auto left = parseTerm();

    // handle + and -
    while (currentToken().type == TokenType::PLUS ||
           currentToken().type == TokenType::MINUS) {

        string op = currentToken().value;
        pos++;

        auto right = parseTerm();
        left = make_unique<BinaryExpr>(move(left), op, move(right));
    }

    // 🔥 NEW: handle comparison (>, <)
    if (currentToken().type == TokenType::GREATER ||
        currentToken().type == TokenType::LESS) {

        string op = currentToken().value;
        pos++;

        auto right = parseTerm();
        left = make_unique<BinaryExpr>(move(left), op, move(right));
    }

    return left;
}
unique_ptr<Stmt> Parser::parseStatement() {

    // int x = expr;
    if (currentToken().type == TokenType::INT) {
        pos++;

        string varName = currentToken().value;
        pos++;

        pos++; // =

        auto expr = parseExpression();

        pos++; // ;

        return make_unique<AssignStmt>(varName, move(expr));
    }

    // print(expr);
    else if (currentToken().type == TokenType::PRINT) {
        pos++; // print
        pos++; // (

        auto expr = parseExpression();

        pos++; // )
        pos++; // ;

        return make_unique<PrintStmt>(move(expr));
    }

    // 🔥 IF STATEMENT
    else if (currentToken().type == TokenType::IF) {
        pos++; // if
        pos++; // (

        auto condition = parseExpression();

        pos++; // )
        pos++; // {

        auto thenBranch = parseBlock();

        vector<unique_ptr<Stmt>> elseBranch;

        if (currentToken().type == TokenType::ELSE) {
            pos++; // else
            pos++; // {

            elseBranch = parseBlock();
        }

        return make_unique<IfStmt>(move(condition), move(thenBranch), move(elseBranch));
    }

    throw runtime_error("Unknown statement");
}

vector<unique_ptr<Stmt>> Parser::parseBlock() {
    vector<unique_ptr<Stmt>> statements;

    while (currentToken().type != TokenType::RBRACE) {
        statements.push_back(parseStatement());
    }

    pos++; // consume '}'
    return statements;
}

// MAIN PARSER
vector<unique_ptr<Stmt>> Parser::parse() {
    vector<unique_ptr<Stmt>> statements;

    while (currentToken().type != TokenType::END_OF_FILE) {
        statements.push_back(parseStatement());
    }

    return statements;
}
