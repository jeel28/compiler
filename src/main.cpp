#include <iostream>
#include "lexer/lexer.h"
using namespace std;

int main() {
    string code = "int x = 10; print(x);";

    Lexer lexer(code);
    auto tokens = lexer.tokenize();

    for (auto& token : tokens) {
        cout << (int)token.type << " : " << token.value << endl;
    }

    return 0;
}