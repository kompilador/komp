#include <komp/parser/Token.hpp>
#include <ostream>

namespace komp {
auto print_token_type(std::ostream& os, TokenType type) -> std::ostream& {
  switch (type) {
    case TokenType::Dot:
      return os << "Dot";
    case TokenType::Colon:
      return os << "Colon";
    case TokenType::QuestionMark:
      return os << "QuestionMark";
    case TokenType::Tilde:
      return os << "Tilde";
    case TokenType::ShiftLeft:
      return os << "ShiftLeft";
    case TokenType::ShiftRight:
      return os << "ShiftRight";
    case TokenType::ShiftLeftAssign:
      return os << "ShiftLeftAssign";
    case TokenType::ShiftRightAssign:
      return os << "ShiftRightAssign";
    case TokenType::BitwiseAnd:
      return os << "BitwiseAnd";
    case TokenType::BitwiseOr:
      return os << "BitwiseOr";
    case TokenType::BitwiseXor:
      return os << "BitwiseXor";
    case TokenType::BitwiseAndAssign:
      return os << "BitwiseAndAssign";
    case TokenType::BitwiseOrAssign:
      return os << "BitwiseOrAssign";
    case TokenType::BitwiseXorAssign:
      return os << "BitwiseXorAssign";
    case TokenType::Other:
      return os << "Other";
    case TokenType::KIf:
      return os << "KIf";
    case TokenType::KElse:
      return os << "KElse";
    case TokenType::KWhile:
      return os << "KWhile";
    case TokenType::KFor:
      return os << "KFor";
    case TokenType::KReturn:
      return os << "KReturn";
    case TokenType::KInt:
      return os << "KInt";
    case TokenType::KVoid:
      return os << "KVoid";
    case TokenType::Identifier:
      return os << "Identifier";
    case TokenType::Literal:
      return os << "Literal";
    case TokenType::EndOfFile:
      return os << "EndOfFile";
    default:
      return os << "UnknownTokenType";
  }
}

auto print_token(std::ostream& os, const Token& token) -> std::ostream& {
  os << "Token<(" << token.line << ":" << token.column << "); ";
  print_token_type(os, token.type) << ", '" << token.lexeme << "'>";
  return os;
}

}  // namespace komp