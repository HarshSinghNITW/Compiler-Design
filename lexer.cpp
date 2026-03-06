#include "lexer.h"
#include "error_handler.h"
#include <cctype>
#include <iostream>

Lexer::Lexer(const std::string& source)
    : source_(source), pos_(0), line_(1), hasLexicalError_(false) {}

char Lexer::peek() const {
    if (pos_ >= source_.size()) return '\0';
    return source_[pos_];
}

char Lexer::advance() {
    if (pos_ >= source_.size()) return '\0';
    char c = source_[pos_++];
    if (c == '\n') line_++;
    return c;
}

bool Lexer::isAtEnd() const {
    return pos_ >= source_.size();
}

void Lexer::skipWhitespace() {
    while (!isAtEnd()) {
        char c = peek();
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') advance();
        else if (c == '/' && pos_ + 1 < source_.size() && source_[pos_ + 1] == '/')
            skipComment();
        else break;
    }
}

void Lexer::skipComment() {
    while (!isAtEnd() && peek() != '\n') advance();
}

Token Lexer::scanNumber() {
    int startLine = line_;
    std::string num;
    while (!isAtEnd() && std::isdigit(static_cast<unsigned char>(peek())))
        num += advance();
    if (!isAtEnd()) {
        char c = peek();
        if (std::isalpha(static_cast<unsigned char>(c)) || c == '.') {
            hasLexicalError_ = true;
            ErrorContext ctx;
            ctx.line = startLine;
            ctx.tokenOrSymbol = num + c;
            printError(startLine, ErrorType::ERR_INVALID_NUMBER, ctx);
            return makeErrorToken("invalid number");
        }
    }
    return Token(TokenType::NUMBER, num, startLine);
}

Token Lexer::scanIdentifierOrKeyword() {
    int startLine = line_;
    std::string id;
    if (!isAtEnd() && (std::isalpha(static_cast<unsigned char>(peek())) || peek() == '_'))
        id += advance();
    else {
        hasLexicalError_ = true;
        ErrorContext ctx;
        ctx.line = startLine;
        ctx.tokenOrSymbol = std::string(1, peek());
        printError(startLine, ErrorType::ERR_INVALID_IDENTIFIER, ctx);
        return makeErrorToken("invalid identifier");
    }
    while (!isAtEnd() && (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_'))
        id += advance();

    if (id == "int")   return Token(TokenType::KEYWORD_INT, id, startLine);
    if (id == "main")  return Token(TokenType::KEYWORD_MAIN, id, startLine);
    if (id == "if")    return Token(TokenType::KEYWORD_IF, id, startLine);
    if (id == "else")  return Token(TokenType::KEYWORD_ELSE, id, startLine);
    if (id == "while") return Token(TokenType::KEYWORD_WHILE, id, startLine);
    if (id == "printf") return Token(TokenType::KEYWORD_PRINTF, id, startLine);
    return Token(TokenType::IDENTIFIER, id, startLine);
}

Token Lexer::scanString() {
    int startLine = line_;
    advance(); // consume opening "
    std::string str;
    while (!isAtEnd() && peek() != '"') {
        if (peek() == '\n') {
            hasLexicalError_ = true;
            ErrorContext ctx;
            ctx.line = startLine;
            printError(startLine, ErrorType::ERR_UNTERMINATED_STRING, ctx);
            return makeErrorToken("unterminated string");
        }
        str += advance();
    }
    if (isAtEnd()) {
        hasLexicalError_ = true;
        ErrorContext ctx;
        ctx.line = startLine;
        printError(startLine, ErrorType::ERR_UNTERMINATED_STRING, ctx);
        return makeErrorToken("unterminated string");
    }
    advance(); // consume closing "
    return Token(TokenType::STRING_LITERAL, str, startLine);
}

Token Lexer::makeErrorToken(const std::string& msg) {
    return Token(TokenType::ERROR_TOKEN, msg, line_);
}

Token Lexer::getNextToken() {
    skipWhitespace();
    if (isAtEnd()) return Token(TokenType::END_OF_FILE, "", line_);

    int startLine = line_;
    char c = advance();

    if (std::isdigit(static_cast<unsigned char>(c))) {
        pos_--;  // backup and re-scan as number
        return scanNumber();
    }
    if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
        pos_--; line_ = startLine;
        return scanIdentifierOrKeyword();
    }

    switch (c) {
        case ';': return Token(TokenType::SEMICOLON, ";", startLine);
        case '(': return Token(TokenType::LPAREN, "(", startLine);
        case ')': return Token(TokenType::RPAREN, ")", startLine);
        case '{': return Token(TokenType::LBRACE, "{", startLine);
        case '}': return Token(TokenType::RBRACE, "}", startLine);
        case ',': return Token(TokenType::COMMA, ",", startLine);
        case '+': return Token(TokenType::PLUS, "+", startLine);
        case '-': return Token(TokenType::MINUS, "-", startLine);
        case '*': return Token(TokenType::STAR, "*", startLine);
        case '/': return Token(TokenType::SLASH, "/", startLine);
        case '=':
            if (!isAtEnd() && peek() == '=') { advance(); return Token(TokenType::EQ, "==", startLine); }
            return Token(TokenType::ASSIGN, "=", startLine);
        case '!': {
            if (!isAtEnd() && peek() == '=') { advance(); return Token(TokenType::NE, "!=", startLine); }
            hasLexicalError_ = true;
            ErrorContext ctx; ctx.line = startLine; ctx.tokenOrSymbol = "!";
            printError(startLine, ErrorType::ERR_UNKNOWN_SYMBOL, ctx);
            return makeErrorToken("!");
        }
        case '<':
            if (!isAtEnd() && peek() == '=') { advance(); return Token(TokenType::LE, "<=", startLine); }
            return Token(TokenType::LT, "<", startLine);
        case '>':
            if (!isAtEnd() && peek() == '=') { advance(); return Token(TokenType::GE, ">=", startLine); }
            return Token(TokenType::GT, ">", startLine);
        case '"':
            pos_--; line_ = startLine;
            return scanString();
        default: {
            hasLexicalError_ = true;
            ErrorContext ctx;
            ctx.line = startLine;
            ctx.tokenOrSymbol = std::string(1, c);
            printError(startLine, ErrorType::ERR_UNKNOWN_SYMBOL, ctx);
            return makeErrorToken(ctx.tokenOrSymbol);
        }
    }
}

void Lexer::reset() {
    pos_ = 0;
    line_ = 1;
    tokens_.clear();
}

std::string Lexer::tokenTypeToString(TokenType t) const {
    switch (t) {
        case TokenType::KEYWORD_INT:    return "KEYWORD(int)";
        case TokenType::KEYWORD_MAIN:   return "KEYWORD(main)";
        case TokenType::KEYWORD_IF:     return "KEYWORD(if)";
        case TokenType::KEYWORD_ELSE:   return "KEYWORD(else)";
        case TokenType::KEYWORD_WHILE:  return "KEYWORD(while)";
        case TokenType::KEYWORD_PRINTF: return "KEYWORD(printf)";
        case TokenType::IDENTIFIER:     return "IDENTIFIER";
        case TokenType::NUMBER:         return "NUMBER";
        case TokenType::STRING_LITERAL: return "STRING_LITERAL";
        case TokenType::ASSIGN:         return "ASSIGN";
        case TokenType::PLUS:           return "OPERATOR(+)";
        case TokenType::MINUS:          return "OPERATOR(-)";
        case TokenType::STAR:           return "OPERATOR(*)";
        case TokenType::SLASH:          return "OPERATOR(/)";
        case TokenType::EQ:             return "OPERATOR(==)";
        case TokenType::NE:             return "OPERATOR(!=)";
        case TokenType::LT:             return "OPERATOR(<)";
        case TokenType::GT:             return "OPERATOR(>)";
        case TokenType::LE:             return "OPERATOR(<=)";
        case TokenType::GE:             return "OPERATOR(>=)";
        case TokenType::SEMICOLON:      return "SEMICOLON(;)";
        case TokenType::LPAREN:         return "DELIMITER(()";
        case TokenType::RPAREN:         return "DELIMITER())";
        case TokenType::LBRACE:         return "DELIMITER({)";
        case TokenType::RBRACE:         return "DELIMITER(})";
        case TokenType::COMMA:          return "COMMA(,)";
        case TokenType::END_OF_FILE:    return "END_OF_FILE";
        case TokenType::ERROR_TOKEN:    return "ERROR";
        default:                        return "?";
    }
}

const std::vector<Token>& Lexer::getAllTokens() {
    if (!tokens_.empty()) return tokens_;
    reset();
    Token t = getNextToken();
    while (t.type != TokenType::END_OF_FILE && t.type != TokenType::ERROR_TOKEN) {
        tokens_.push_back(t);
        t = getNextToken();
    }
    tokens_.push_back(t);
    return tokens_;
}
