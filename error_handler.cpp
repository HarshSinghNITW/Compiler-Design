#include "error_handler.h"
#include <iostream>
#include <cstdio>

std::string getHumanReadableExplanation(ErrorType type, const ErrorContext& ctx) {
    switch (type) {
        case ErrorType::ERR_INVALID_IDENTIFIER:
            return "Invalid identifier. Variable names must start with a letter or underscore, "
                   "and contain only letters, digits, or underscores.";
        case ErrorType::ERR_UNKNOWN_SYMBOL:
            return "Unknown symbol '" + ctx.tokenOrSymbol + "'. This character is not part of "
                   "the supported C subset.";
        case ErrorType::ERR_INVALID_NUMBER:
            return "Invalid number format. Use integer literals only (e.g. 0, 42).";
        case ErrorType::ERR_UNTERMINATED_STRING:
            return "String literal is not closed. Add a closing double quote '\"'.";

        case ErrorType::ERR_MISSING_SEMICOLON:
            return "Every statement in C must end with a semicolon. Add ';' at the end of this line.";
        case ErrorType::ERR_UNMATCHED_BRACE:
            if (!ctx.tokenOrSymbol.empty() && ctx.tokenOrSymbol[0] == '}')
                return "There is a closing brace '}' without a matching opening brace '{'.";
            return "There is an opening brace '{' without a matching closing brace '}'.";
        case ErrorType::ERR_UNMATCHED_PAREN:
            if (!ctx.tokenOrSymbol.empty() && ctx.tokenOrSymbol[0] == ')')
                return "There is a closing parenthesis ')' without a matching opening '('.";
            return "There is an opening parenthesis '(' without a matching closing ')'.";
        case ErrorType::ERR_MISSING_PAREN:
            return "Missing parenthesis. " + (ctx.expected.empty() ? "Check your condition or expression." : ctx.expected);
        case ErrorType::ERR_UNEXPECTED_TOKEN:
            return "Unexpected token '" + ctx.tokenOrSymbol + "' here. " +
                   (ctx.expected.empty() ? "" : "Expected: " + ctx.expected + ".");
        case ErrorType::ERR_EXPECTED_EXPRESSION:
            return "Expected an expression here (e.g. a number, variable, or arithmetic expression).";
        case ErrorType::ERR_EXPECTED_IDENTIFIER:
            return "Expected a variable name (identifier) here.";
        case ErrorType::ERR_EXPECTED_MAIN:
            return "Program must start with 'int main()'. Place 'int main() { ... }' at the beginning.";
        case ErrorType::ERR_EMPTY_PROGRAM:
            return "Program is empty or has no valid statements.";

        default:
            return "An error occurred. Check the line and fix the syntax.";
    }
}

void printError(int line, ErrorType type, const ErrorContext& ctx) {
    std::string explanation = getHumanReadableExplanation(type, ctx);
    std::cout << "Line " << line << ":\n";
    std::cout << explanation << "\n";
    if (type == ErrorType::ERR_MISSING_SEMICOLON)
        std::cout << "C requires ';' at the end of every statement.\n";
    std::cout << "\n";
}
