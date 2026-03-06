#include "lexer.h"
#include "parser.h"
#include "error_handler.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

static std::string readFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) {
        std::cerr << "Error: Cannot open file '" << path << "'.\n";
        return "";
    }
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: " << (argv[0] ? argv[0] : "compiler") << " input.c\n";
        std::cout << "Reads a C subset source file and reports lexical/syntax errors in plain English.\n";
        return 1;
    } 

    std::string source = readFile(argv[1]);
    if (source.empty()) return 1;


    Lexer lexer(source);
    std::vector<Token> tokens;
    while (true) {
        Token t = lexer.getNextToken();
        if (t.type == TokenType::END_OF_FILE) break;
        if (t.type == TokenType::ERROR_TOKEN) {
            tokens.push_back(t);
            break;
        }
        tokens.push_back(t);
    }

    if (lexer.hasError()) {
        std::cout << "Lexical analysis found errors (see above).\n";
        return 2;
    }
    tokens.push_back(Token(TokenType::END_OF_FILE, "", tokens.empty() ? 1 : tokens.back().line));


    Parser parser(tokens);
    std::unique_ptr<ProgramNode> ast = parser.parse();

    if (parser.hasError()) {
        std::cout << "Syntax analysis found errors (see above).\n";
        return 3;
    }

    std::cout << "No errors. Parsing successful.\n";
    return 0;
}
