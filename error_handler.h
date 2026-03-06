#ifndef ERROR_HANDLER_H
#define ERROR_HANDLER_H

#include <string>

enum class ErrorType {
    ERR_INVALID_IDENTIFIER,
    ERR_UNKNOWN_SYMBOL,
    ERR_INVALID_NUMBER,
    ERR_UNTERMINATED_STRING,
    ERR_MISSING_SEMICOLON,
    ERR_UNMATCHED_BRACE,
    ERR_UNMATCHED_PAREN,
    ERR_MISSING_PAREN,
    ERR_UNEXPECTED_TOKEN,
    ERR_EXPECTED_EXPRESSION,
    ERR_EXPECTED_IDENTIFIER,
    ERR_EXPECTED_MAIN,
    ERR_EMPTY_PROGRAM,
    ERR_GENERIC
};

struct ErrorContext {
    int line = 0;
    std::string tokenOrSymbol;
    std::string expected;
};

std::string getHumanReadableExplanation(ErrorType type, const ErrorContext& ctx);

void printError(int line, ErrorType type, const ErrorContext& ctx);

#endif // ERROR_HANDLER_H
