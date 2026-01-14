#ifndef KOMP_AST_EXPR_HPP_
#define KOMP_AST_EXPR_HPP_

#include <komp/parser/Token.hpp>
#include <memory>
#include <variant>

namespace komp {
struct BinaryExpr;
struct UnaryExpr;

using Expr = std::variant<BinaryExpr, UnaryExpr>;
using ExprPtr = std::unique_ptr<Expr>;

struct BinaryExpr {
  ExprPtr left;
  Token op;
  ExprPtr right;
};

struct UnaryExpr {
  Token op;
  ExprPtr operand;
};

template <class R>
class ExprVisitor {
 public:
  auto visit(const ExprPtr& expr) -> R {
    return std::visit([this](const auto& e) { return this->visit(e); }, *expr);
  }
  virtual auto visit(const BinaryExpr& expr) -> R = 0;
  virtual auto visit(const UnaryExpr& expr) -> R = 0;
};

}  // namespace komp

#endif  // KOMP_AST_EXPR_HPP_
