#include "parser.h"
#include "error_handler.h"
#include <iostream>

Parser::Parser(std::vector<Token> tokens)
    : tokens_(std::move(tokens)), pos_(0), hasSyntaxError_(false) {}

const Token& Parser::current() const {
    if (pos_ >= tokens_.size()) return tokens_.back();
    return tokens_[pos_];
}

const Token& Parser::peek() const {
    if (pos_ >= tokens_.size()) return tokens_.back();
    return tokens_[pos_];
}

bool Parser::check(TokenType type) const {
    if (pos_ >= tokens_.size()) return type == TokenType::END_OF_FILE;
    return tokens_[pos_].type == type;
}

bool Parser::advance() {
    if (pos_ < tokens_.size()) { pos_++; return true; }
    return false;
}

bool Parser::expect(TokenType type, ErrorType err, const std::string& expectedStr) {
    if (check(type)) { advance(); return true; }
    ErrorContext ctx;
    ctx.line = current().line;
    ctx.tokenOrSymbol = current().value;
    ctx.expected = expectedStr;
    reportError(err, ctx);
    return false;
}

void Parser::reportError(ErrorType type, const ErrorContext& ctx) {
    hasSyntaxError_ = true;
    printError(ctx.line, type, ctx);
}

std::unique_ptr<ProgramNode> Parser::parse() {
    auto program = std::make_unique<ProgramNode>();
    if (tokens_.empty() || (tokens_.size() == 1 && tokens_[0].type == TokenType::END_OF_FILE)) {
        ErrorContext ctx;
        ctx.line = 1;
        reportError(ErrorType::ERR_EMPTY_PROGRAM, ctx);
        return program;
    }
    if (!check(TokenType::KEYWORD_INT)) {
        ErrorContext ctx;
        ctx.line = current().line;
        ctx.tokenOrSymbol = current().value;
        reportError(ErrorType::ERR_EXPECTED_MAIN, ctx);
        return program;
    }
    advance();
    if (!expect(TokenType::KEYWORD_MAIN, ErrorType::ERR_EXPECTED_MAIN, "main")) return program;
    if (!expect(TokenType::LPAREN, ErrorType::ERR_MISSING_PAREN, "(")) return program;
    if (!expect(TokenType::RPAREN, ErrorType::ERR_UNMATCHED_PAREN, ")")) return program;
    if (!expect(TokenType::LBRACE, ErrorType::ERR_UNMATCHED_BRACE, "{")) return program;

    parseBlock(program.get());

    if (!check(TokenType::RBRACE)) {
        ErrorContext ctx;
        ctx.line = current().line;
        ctx.tokenOrSymbol = current().value;
        reportError(ErrorType::ERR_UNMATCHED_BRACE, ctx);
    } else {
        advance();
    }
    return program;
}

void Parser::parseBlock(ProgramNode* program) {
    while (pos_ < tokens_.size()) {
        if (check(TokenType::RBRACE)) return;
        if (check(TokenType::KEYWORD_INT)) {
            auto decl = parseDeclaration();
            if (decl) program->declarations.push_back(std::move(decl));
        } else if (check(TokenType::IDENTIFIER) || check(TokenType::KEYWORD_IF) ||
                   check(TokenType::KEYWORD_WHILE) || check(TokenType::KEYWORD_PRINTF)) {
            auto stmt = parseStatement();
            if (stmt) program->statements.push_back(std::move(stmt));
        } else if (check(TokenType::END_OF_FILE)) {
            return;
        } else {
            ErrorContext ctx;
            ctx.line = current().line;
            ctx.tokenOrSymbol = current().value;
            ctx.expected = "declaration, assignment, if, while, or printf";
            reportError(ErrorType::ERR_UNEXPECTED_TOKEN, ctx);
            advance();
        }
    }
}

std::unique_ptr<ASTNode> Parser::parseDeclaration() {
    int line = current().line;
    advance(); // consume int
    if (!check(TokenType::IDENTIFIER)) {
        ErrorContext ctx;
        ctx.line = current().line;
        ctx.tokenOrSymbol = current().value;
        ctx.expected = "variable name";
        reportError(ErrorType::ERR_EXPECTED_IDENTIFIER, ctx);
        advance();
        return nullptr;
    }
    auto decl = std::make_unique<DeclarationNode>();
    decl->name = current().value;
    advance();
    if (!check(TokenType::SEMICOLON)) {
        ErrorContext ctx;
        ctx.line = current().line;
        ctx.tokenOrSymbol = current().value;
        reportError(ErrorType::ERR_MISSING_SEMICOLON, ctx);
    } else {
        advance();
    }
    return decl;
}

std::unique_ptr<ASTNode> Parser::parseStatement() 
{
    if (check(TokenType::KEYWORD_IF)) return parseIfStatement();
    if (check(TokenType::KEYWORD_WHILE)) return parseWhileStatement();
    if (check(TokenType::KEYWORD_PRINTF)) return parsePrintfStatement();
    if (check(TokenType::IDENTIFIER)) return parseAssignment();
    return nullptr;
}


std::unique_ptr<AssignmentNode> Parser::parseAssignment() {
    std::string name = current().value;
    int line = current().line;
    advance();
    if (!check(TokenType::ASSIGN)) {
        ErrorContext ctx;
        ctx.line = current().line;
        ctx.tokenOrSymbol = current().value;
        ctx.expected = "=";
        reportError(ErrorType::ERR_UNEXPECTED_TOKEN, ctx);
        return nullptr;
    }
    advance();
    auto expr = parseExpression();
    if (!expr) {
        ErrorContext ctx;
        ctx.line = current().line;
        reportError(ErrorType::ERR_EXPECTED_EXPRESSION, ctx);
    }
    if (!check(TokenType::SEMICOLON)) {
        ErrorContext ctx;
        ctx.line = current().line;
        ctx.tokenOrSymbol = current().value;
        reportError(ErrorType::ERR_MISSING_SEMICOLON, ctx);
    } else {
        advance();
    }
    auto assign = std::make_unique<AssignmentNode>();
    assign->name = name;
    assign->expression = std::move(expr);
    return assign;
}

std::unique_ptr<IfStatementNode> Parser::parseIfStatement() {
    advance(); // if
    if (!expect(TokenType::LPAREN, ErrorType::ERR_MISSING_PAREN, "(")) return nullptr;
    auto cond = parseExpression();
    if (!cond) {
        ErrorContext ctx;
        ctx.line = current().line;
        reportError(ErrorType::ERR_EXPECTED_EXPRESSION, ctx);
    }
    if (!expect(TokenType::RPAREN, ErrorType::ERR_UNMATCHED_PAREN, ")")) return nullptr;
    if (!expect(TokenType::LBRACE, ErrorType::ERR_UNMATCHED_BRACE, "{")) return nullptr;

    auto node = std::make_unique<IfStatementNode>();   
    node->condition = std::move(cond);
    // Parse inner block (simplified: statements until })
    while (pos_ < tokens_.size() && !check(TokenType::RBRACE)) {
        if (check(TokenType::KEYWORD_INT)) {
            auto decl = parseDeclaration();
            if (decl) node->thenBody.push_back(std::move(decl));
        } else if (check(TokenType::IDENTIFIER) || check(TokenType::KEYWORD_IF) ||
                   check(TokenType::KEYWORD_WHILE) || check(TokenType::KEYWORD_PRINTF)) {
            auto stmt = parseStatement();
            if (stmt) node->thenBody.push_back(std::move(stmt));
        } else {
            ErrorContext ctx;
            ctx.line = current().line;
            ctx.tokenOrSymbol = current().value;
            reportError(ErrorType::ERR_UNEXPECTED_TOKEN, ctx);
            advance();
        }
    }
    if (!expect(TokenType::RBRACE, ErrorType::ERR_UNMATCHED_BRACE, "}")) return node;
    return node;
}

std::unique_ptr<WhileStatementNode> Parser::parseWhileStatement() {
    advance(); // while
    if (!expect(TokenType::LPAREN, ErrorType::ERR_MISSING_PAREN, "(")) return nullptr;
    auto cond = parseExpression();
    if (!cond) {
        ErrorContext ctx;
        ctx.line = current().line;
        reportError(ErrorType::ERR_EXPECTED_EXPRESSION, ctx);
    }
    if (!expect(TokenType::RPAREN, ErrorType::ERR_UNMATCHED_PAREN, ")")) return nullptr;
    if (!expect(TokenType::LBRACE, ErrorType::ERR_UNMATCHED_BRACE, "{")) return nullptr;

    auto node = std::make_unique<WhileStatementNode>();
    node->condition = std::move(cond);
    while (pos_ < tokens_.size() && !check(TokenType::RBRACE)) {
        if (check(TokenType::KEYWORD_INT)) {
            auto decl = parseDeclaration();
            if (decl) node->body.push_back(std::move(decl));
        } else if (check(TokenType::IDENTIFIER) || check(TokenType::KEYWORD_IF) ||
                   check(TokenType::KEYWORD_WHILE) || check(TokenType::KEYWORD_PRINTF)) {
            auto stmt = parseStatement();
            if (stmt) node->body.push_back(std::move(stmt));
        } else {
            ErrorContext ctx;
            ctx.line = current().line;
            ctx.tokenOrSymbol = current().value;
            reportError(ErrorType::ERR_UNEXPECTED_TOKEN, ctx);
            advance();
        }
    }
    if (!expect(TokenType::RBRACE, ErrorType::ERR_UNMATCHED_BRACE, "}")) return node;
    return node;
}

std::unique_ptr<PrintfStatementNode> Parser::parsePrintfStatement() {
    advance(); // printf
    if (!expect(TokenType::LPAREN, ErrorType::ERR_MISSING_PAREN, "(")) return nullptr;
    if (!check(TokenType::STRING_LITERAL)) {
        ErrorContext ctx;
        ctx.line = current().line;
        ctx.tokenOrSymbol = current().value;
        ctx.expected = "string literal";
        reportError(ErrorType::ERR_UNEXPECTED_TOKEN, ctx);
        advance();
        return nullptr;
    }
    auto node = std::make_unique<PrintfStatementNode>();
    node->formatString = current().value;
    advance();
    if (!expect(TokenType::RPAREN, ErrorType::ERR_UNMATCHED_PAREN, ")")) return node;
    if (!check(TokenType::SEMICOLON)) {
        ErrorContext ctx;
        ctx.line = current().line;
        reportError(ErrorType::ERR_MISSING_SEMICOLON, ctx);
    } else {
        advance();
    }
    return node;
}

std::unique_ptr<ExpressionNode> Parser::parseExpression() {
    auto left = parseTerm();
    if (!left) return nullptr;
    while (pos_ < tokens_.size()) {
        TokenType t = current().type;
        if (t != TokenType::PLUS && t != TokenType::MINUS &&
            t != TokenType::EQ && t != TokenType::NE &&
            t != TokenType::LT && t != TokenType::GT && t != TokenType::LE && t != TokenType::GE)
            break;
        std::string op = current().value;
        advance();
        auto right = parseTerm();
        if (!right) {
            ErrorContext ctx;
            ctx.line = current().line;
            reportError(ErrorType::ERR_EXPECTED_EXPRESSION, ctx);
            return left;
        }
        auto bin = std::make_unique<ExpressionNode>();
        bin->kind = ExpressionNode::ExprKind::BINARY_OP;
        bin->left = std::move(left);
        bin->right = std::move(right);
        bin->op = op;
        left = std::move(bin);
    }
    return left;
}

std::unique_ptr<ExpressionNode> Parser::parseTerm() {
    auto left = parseFactor();
    if (!left) return nullptr;
    while (pos_ < tokens_.size() &&
           (current().type == TokenType::STAR || current().type == TokenType::SLASH)) {
        std::string op = current().value;
        advance();
        auto right = parseFactor();
        if (!right) {
            ErrorContext ctx;
            ctx.line = current().line;
            reportError(ErrorType::ERR_EXPECTED_EXPRESSION, ctx);
            return left;
        }
        auto bin = std::make_unique<ExpressionNode>();
        bin->kind = ExpressionNode::ExprKind::BINARY_OP;
        bin->left = std::move(left);
        bin->right = std::move(right);
        bin->op = op;
        left = std::move(bin);
    }
    return left;
}

std::unique_ptr<ExpressionNode> Parser::parseFactor() {
    if (pos_ >= tokens_.size()) return nullptr;
    if (check(TokenType::NUMBER)) {
        auto n = std::make_unique<ExpressionNode>();
        n->kind = ExpressionNode::ExprKind::NUMBER;
        n->value = current().value;
        advance();
        return n;
    }
    if (check(TokenType::IDENTIFIER)) {
        auto n = std::make_unique<ExpressionNode>();
        n->kind = ExpressionNode::ExprKind::IDENTIFIER;
        n->value = current().value;
        advance();
        return n;
    }
    if (check(TokenType::LPAREN)) {
        advance();
        auto expr = parseExpression();
        if (!expect(TokenType::RPAREN, ErrorType::ERR_UNMATCHED_PAREN, ")")) return expr;
        return expr;
    }
    ErrorContext ctx;
    ctx.line = current().line;
    ctx.tokenOrSymbol = current().value;
    ctx.expected = "number, variable, or ( expression )";
    reportError(ErrorType::ERR_EXPECTED_EXPRESSION, ctx);
    advance();
    return nullptr;
}
