#ifndef KOMP_AST_STMT_HPP_
#define KOMP_AST_STMT_HPP_

#include <komp/ast/Expr.hpp>
#include <memory>
#include <variant>

namespace komp {
struct ReturnStmt;
struct ExprStmt;

using Stmt = std::variant<ReturnStmt, ExprStmt>;
using StmtPtr = std::unique_ptr<Stmt>;

struct ReturnStmt {
  ExprPtr return_value;
};

struct ExprStmt {
  ExprPtr expr;
};

template <class R>
struct StmtVisitor {
  virtual auto visit(const ReturnStmt& stmt) -> R = 0;
  virtual auto visit(const ExprStmt& stmt) -> R = 0;
};

}  // namespace komp

#endif  // KOMP_AST_STMT_HPP_
