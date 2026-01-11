#include <komp/SourceFile.hpp>
#include <komp/parser/Lexer.hpp>
#include <komp/parser/Token.hpp>

namespace komp {
auto begin(SourceFile const& source_file) -> Lexer {
  return Lexer{source_file.content};
}

auto end(SourceFile const&) -> FinishedLexer { return FinishedLexer{}; }
}  // namespace komp