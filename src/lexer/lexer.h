#pragma once
#include <string>
#include <vector>
#include "token.h"

class Lexer {
private:
    std::string input;
    int pos;

    char currentChar();

public:
    Lexer(const std::string& input);
    std::vector<Token> tokenize();
};