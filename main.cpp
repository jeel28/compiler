#include <iostream>
#include "lexer/lexer.h"
#include "parser/parser.h"
#include "interpreter/interpreter.h"

using namespace std;

int main() {
    // 👇 Test program (you can modify this)
    string code = R"(
        int x = 4;

        if (x > 5) {
            print(x);
        } else {
            print(0);
        }
    )";

    try {
        // Step 1: Lexer
        Lexer lexer(code);
        auto tokens = lexer.tokenize();

        // (Optional Debug)
        cout << "Tokens:\n";
        for (auto &t : tokens) {
            cout << (int)t.type << " : " << t.value << endl;
        }

        cout << "\nParsing...\n";

        // Step 2: Parser
        Parser parser(tokens);
        auto ast = parser.parse();

        cout << "Execution Output:\n";

        // Step 3: Interpreter
        Interpreter interpreter;
        interpreter.execute(ast);
    }
    catch (exception &e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}