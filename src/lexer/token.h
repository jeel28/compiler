#pragma once
#include <string>
using namespace std;

enum class TokenType {
    INT,
    IDENTIFIER,
    NUMBER,
    EQUAL,
    PLUS,
    MINUS,
    STAR,
    SLASH,
    SEMICOLON,
    LPAREN,
    RPAREN,
    PRINT,
    END_OF_FILE,
    UNKNOWN,
    IF,
    ELSE,
    GREATER,
    LESS,
    LBRACE,
    RBRACE,
    EQUAL_EQUAL,
};

struct Token {
    TokenType type;
    string value;

    Token(TokenType type, string value)
        : type(type), value(value) {}
};