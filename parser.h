#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "ast.h"
#include "error_handler.h"
#include <vector>
#include <memory>

class Parser {
public:
    explicit Parser(std::vector<Token> tokens);
    std::unique_ptr<ProgramNode> parse();
    bool hasError() const { return hasSyntaxError_; }

private:
    std::vector<Token> tokens_;
    size_t pos_;
    bool hasSyntaxError_;

    const Token& current() const;
    const Token& peek() const;
    bool check(TokenType type) const;
    bool advance();
    bool expect(TokenType type, ErrorType err, const std::string& expectedStr = "");

    std::unique_ptr<ProgramNode> parseProgram();
    void parseBlock(ProgramNode* program);
    std::unique_ptr<ASTNode> parseDeclaration();
    std::unique_ptr<ASTNode> parseStatement();
    std::unique_ptr<AssignmentNode> parseAssignment();
    std::unique_ptr<IfStatementNode> parseIfStatement();
    std::unique_ptr<WhileStatementNode> parseWhileStatement();
    std::unique_ptr<PrintfStatementNode> parsePrintfStatement();
    std::unique_ptr<ExpressionNode> parseExpression();
    std::unique_ptr<ExpressionNode> parseTerm();
    std::unique_ptr<ExpressionNode> parseFactor();

    void reportError(ErrorType type, const ErrorContext& ctx);
};

#endif // PARSER_H
