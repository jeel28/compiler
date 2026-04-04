#include "lexer.h"
#include <cctype>

using namespace std;

Lexer::Lexer(const string &input) : input(input), pos(0) {}

char Lexer::currentChar()
{
    if (pos >= input.size())
        return '\0';
    return input[pos];
}

vector<Token> Lexer::tokenize()
{
    vector<Token> tokens;

    while (currentChar() != '\0')
    {
        char ch = currentChar();

        // -------- WHITESPACE --------
        if (isspace(ch))
        {
            pos++;
        }

        // -------- IDENTIFIERS / KEYWORDS --------
        else if (isalpha(ch))
        {
            string word;

            while (isalnum(currentChar()))
            {
                word += currentChar();
                pos++;
            }

            // ✅ ALL keyword checks MUST be here
            if (word == "int")
                tokens.push_back({TokenType::INT, word});
            else if (word == "print")
                tokens.push_back({TokenType::PRINT, word});
            else if (word == "if")
                tokens.push_back({TokenType::IF, word});
            else if (word == "else")
                tokens.push_back({TokenType::ELSE, word});
            else
                tokens.push_back({TokenType::IDENTIFIER, word});
        }

        // -------- NUMBERS --------
        else if (isdigit(ch))
        {
            string number;

            while (isdigit(currentChar()))
            {
                number += currentChar();
                pos++;
            }

            tokens.push_back({TokenType::NUMBER, number});
        }

        // -------- SYMBOLS --------
        else
        {
            switch (ch)
            {
            case '=':
                tokens.push_back({TokenType::EQUAL, "="});
                break;
            case '+':
                tokens.push_back({TokenType::PLUS, "+"});
                break;
            case '-':
                tokens.push_back({TokenType::MINUS, "-"});
                break;
            case '*':
                tokens.push_back({TokenType::STAR, "*"});
                break;
            case '/':
                tokens.push_back({TokenType::SLASH, "/"});
                break;
            case ';':
                tokens.push_back({TokenType::SEMICOLON, ";"});
                break;
            case '(':
                tokens.push_back({TokenType::LPAREN, "("});
                break;
            case ')':
                tokens.push_back({TokenType::RPAREN, ")"});
                break;
            case '>':
                tokens.push_back({TokenType::GREATER, ">"});
                break;
            case '<':
                tokens.push_back({TokenType::LESS, "<"});
                break;
            case '{':
                tokens.push_back({TokenType::LBRACE, "{"});
                break;
            case '}':
                tokens.push_back({TokenType::RBRACE, "}"});
                break;

            default:
                tokens.push_back({TokenType::UNKNOWN, string(1, ch)});
            }

            pos++;
        }
    }

    tokens.push_back({TokenType::END_OF_FILE, ""});
    return tokens;
}