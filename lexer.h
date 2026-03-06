#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

enum class TokenType {
    KEYWORD_INT,
    KEYWORD_MAIN,
    KEYWORD_IF,
    KEYWORD_ELSE,
    KEYWORD_WHILE,
    KEYWORD_PRINTF,
    IDENTIFIER,
    NUMBER,
    STRING_LITERAL,
    ASSIGN,
    PLUS,
    MINUS,
    STAR,
    SLASH,
    EQ,
    NE,
    LT,
    GT,
    LE,
    GE,
    SEMICOLON,
    LPAREN,
    RPAREN,
    LBRACE,
    RBRACE,
    COMMA,
    END_OF_FILE,
    ERROR_TOKEN
};

struct Token {
    TokenType type;
    std::string value;
    int line;

    Token(TokenType t, const std::string& v, int ln)
        : type(t), value(v), line(ln) {}
};

class Lexer {
public:
    explicit Lexer(const std::string& source);
    Token getNextToken();
    const std::vector<Token>& getAllTokens();
    bool hasError() const { return hasLexicalError_; }
    void reset();

private:
    std::string source_;
    size_t pos_; 
    int line_;
    bool hasLexicalError_;
    std::vector<Token> tokens_;

    char peek() const;
    char advance();
    bool isAtEnd() const;
    void skipWhitespace();
    void skipComment();

    Token scanNumber();
    Token scanIdentifierOrKeyword();
    Token scanString();
    Token makeErrorToken(const std::string& msg);
    std::string tokenTypeToString(TokenType t) const;
};

#endif // LEXER_H
