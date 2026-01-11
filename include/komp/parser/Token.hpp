#ifndef KOMP_PARSER_TOKEN_HPP_
#define KOMP_PARSER_TOKEN_HPP_

#include <cstdint>
#include <ostream>
#include <string_view>

namespace komp {
enum class TokenType : std::uint8_t {
  // Punctuation
  Semicolon,
  LeftParen,
  RightParen,
  LeftBrace,
  RightBrace,
  LeftSquare,
  RightSquare,

  // Operators
  Plus,
  Minus,
  Asterisk,
  Slash,
  Percent,
  Equal,
  DoubleEqual,
  NotEqual,
  Less,
  LessEqual,
  Greater,
  GreaterEqual,
  And,
  Or,
  Not,
  PlusAssign,
  MinusAssign,
  AsteriskAssign,
  SlashAssign,
  PercentAssign,
  Increment,
  Decrement,
  Arrow,
  Comma,
  Dot,
  Colon,
  QuestionMark,
  Tilde,
  ShiftLeft,
  ShiftRight,
  ShiftLeftAssign,
  ShiftRightAssign,
  BitwiseAnd,
  BitwiseOr,
  BitwiseXor,
  BitwiseAndAssign,
  BitwiseOrAssign,
  BitwiseXorAssign,
  Other,

  // Keywords
  KIf,
  KElse,
  KWhile,
  KFor,
  KReturn,
  KInt,
  KVoid,

  // Literals
  Identifier,
  Literal,

  EndOfFile
};

enum class LiteralType : std::uint8_t {
  Integer,
  Float,
  Boolean,
};

union LiteralValue {
  int64_t intValue;
  double floatValue;
  bool boolValue;
};

struct Token {
  LiteralValue literalValue;
  std::string_view lexeme;
  size_t line;
  size_t column;

  TokenType type;
  LiteralType literalType;
};

auto print_token_type(std::ostream& os, TokenType type) -> std::ostream&;
auto print_token(std::ostream& os, const Token& token) -> std::ostream&;

}  // namespace komp

#endif  // KOMP_PARSER_TOKEN_HPP_
