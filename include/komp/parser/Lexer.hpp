#ifndef KOMP_PARSER_LEXER_HPP_
#define KOMP_PARSER_LEXER_HPP_

#include <komp/SourceFile.hpp>
#include <komp/parser/Token.hpp>
#include <string_view>

namespace komp {
struct FinishedLexer {};

struct Lexer {
  size_t pos;
  size_t line;
  size_t column;
  std::string_view source;

  Token current_token;

  Lexer(std::string_view src)
      : pos(0),
        line(1),
        column(1),
        source(src),
        current_token{
            .literalValue = {0},
            .lexeme = "",
            .line = 1,
            .column = 1,
            .type = TokenType::EndOfFile,
            .literalType = LiteralType::Integer,
        } {}

  auto operator==(const FinishedLexer&) const -> bool {
    return current_token.type == TokenType::EndOfFile;
  }
  auto operator!=(const FinishedLexer& other) const -> bool {
    return !(*this == other);
  }

  auto operator*() const -> Token const& { return current_token; }

  auto operator++(int) -> Lexer& { return operator++(); }

  auto operator++() -> Lexer& {
    current_token = scan_next_token();
    return *this;
  }

  auto scan_next_token() -> Token;

 private:
  auto skip_whitespace_and_comments() -> void;
  auto scan_identifier_or_keyword() -> Token;
  auto scan_number_literal() -> Token;
};

auto begin(SourceFile const& source_file) -> Lexer;
auto end(SourceFile const&) -> FinishedLexer;

}  // namespace komp

#endif  // KOMP_PARSER_LEXER_HPP_