#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <memory>

struct ASTNode;
struct ProgramNode;
struct DeclarationNode;
struct AssignmentNode;
struct IfStatementNode;
struct WhileStatementNode;
struct PrintfStatementNode;
struct ExpressionNode;

struct ASTNode {
    virtual ~ASTNode() = default;
};

struct ProgramNode : ASTNode {
    std::vector<std::unique_ptr<ASTNode>> declarations;
    std::vector<std::unique_ptr<ASTNode>> statements;
};

struct DeclarationNode : ASTNode {
    std::string name;
};

struct AssignmentNode : ASTNode {
    std::string name;
    std::unique_ptr<ExpressionNode> expression;
};

struct IfStatementNode : ASTNode {
    std::unique_ptr<ExpressionNode> condition;
    std::vector<std::unique_ptr<ASTNode>> thenBody;
};

struct WhileStatementNode : ASTNode {
    std::unique_ptr<ExpressionNode> condition;
    std::vector<std::unique_ptr<ASTNode>> body;
};

struct PrintfStatementNode : ASTNode {
    std::string formatString;
};

struct ExpressionNode : ASTNode {
    enum class ExprKind {
        NUMBER,
        IDENTIFIER,
        BINARY_OP
    };
    ExprKind kind;
    std::string value;
    std::unique_ptr<ExpressionNode> left;
    std::unique_ptr<ExpressionNode> right;
    std::string op;
};

#endif // AST_H
