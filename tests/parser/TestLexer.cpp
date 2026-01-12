#include <gtest/gtest.h>

#include <komp/parser/Lexer.hpp>
#include <komp/parser/Token.hpp>

#define expect_token(lexer, expected_type, expected_lexeme, expected_line, \
                     expected_column)                                      \
  do {                                                                     \
    komp::Token token = *(lexer);                                          \
    EXPECT_EQ(token.type, (expected_type));                                \
    EXPECT_EQ(token.lexeme, (expected_lexeme));                            \
    EXPECT_EQ(token.line, (expected_line));                                \
    EXPECT_EQ(token.column, (expected_column));                            \
  } while (0)

#define expect_token_literal(lexer, expected_type, expected_lexeme,            \
                             expected_line, expected_column, expected_literal) \
  do {                                                                         \
    komp::Token token = *(lexer);                                              \
    EXPECT_EQ(token.type, (expected_type));                                    \
    EXPECT_EQ(token.lexeme, (expected_lexeme));                                \
    EXPECT_EQ(token.line, (expected_line));                                    \
    EXPECT_EQ(token.column, (expected_column));                                \
                                                                               \
    switch (token.literalType) {                                               \
      case komp::LiteralType::Integer:                                         \
        EXPECT_EQ(token.literalValue.intValue, (expected_literal).intValue);   \
        break;                                                                 \
      case komp::LiteralType::Float:                                           \
        EXPECT_EQ(token.literalValue.floatValue,                               \
                  (expected_literal).floatValue);                              \
        break;                                                                 \
      case komp::LiteralType::Boolean:                                         \
        EXPECT_EQ(token.literalValue.boolValue, (expected_literal).boolValue); \
        break;                                                                 \
      default:                                                                 \
        break;                                                                 \
    }                                                                          \
  } while (0)

TEST(TestLexer, TestPunctuation) {
  const char* source = R"(( ) { } ; , [ ] . )";
  komp::SourceFile source_file("test_input", source);

  auto lexer = komp::begin(source_file);
  expect_token(++lexer, komp::TokenType::LeftParen, "(", 1, 1);
  expect_token(++lexer, komp::TokenType::RightParen, ")", 1, 3);

  expect_token(++lexer, komp::TokenType::LeftBrace, "{", 1, 5);
  expect_token(++lexer, komp::TokenType::RightBrace, "}", 1, 7);

  expect_token(++lexer, komp::TokenType::Semicolon, ";", 1, 9);
  expect_token(++lexer, komp::TokenType::Comma, ",", 1, 11);

  expect_token(++lexer, komp::TokenType::LeftSquare, "[", 1, 13);
  expect_token(++lexer, komp::TokenType::RightSquare, "]", 1, 15);
  expect_token(++lexer, komp::TokenType::Dot, ".", 1, 17);

  expect_token(++lexer, komp::TokenType::EndOfFile, "", 1, 19);

  EXPECT_EQ(lexer, komp::end(source_file));
}

TEST(TestLexer, TestOperators) {
  const char* source = R"(+ - * / % = == != < <= > >= && || !
    += -= *= /= %= ++ -- -> , : ? ~ >> <<
    <<= >>= & | ^ &= |= ^=
  )";
  komp::SourceFile source_file("test_input", source);

  auto lexer = komp::begin(source_file);
  expect_token(++lexer, komp::TokenType::Plus, "+", 1, 1);
  expect_token(++lexer, komp::TokenType::Minus, "-", 1, 3);
  expect_token(++lexer, komp::TokenType::Asterisk, "*", 1, 5);
  expect_token(++lexer, komp::TokenType::Slash, "/", 1, 7);
  expect_token(++lexer, komp::TokenType::Percent, "%", 1, 9);
  expect_token(++lexer, komp::TokenType::Equal, "=", 1, 11);
  expect_token(++lexer, komp::TokenType::DoubleEqual, "==", 1, 13);
  expect_token(++lexer, komp::TokenType::NotEqual, "!=", 1, 16);
  expect_token(++lexer, komp::TokenType::Less, "<", 1, 19);
  expect_token(++lexer, komp::TokenType::LessEqual, "<=", 1, 21);
  expect_token(++lexer, komp::TokenType::Greater, ">", 1, 24);
  expect_token(++lexer, komp::TokenType::GreaterEqual, ">=", 1, 26);
  expect_token(++lexer, komp::TokenType::And, "&&", 1, 29);
  expect_token(++lexer, komp::TokenType::Or, "||", 1, 31);
  expect_token(++lexer, komp::TokenType::Not, "!", 1, 34);

  expect_token(++lexer, komp::TokenType::PlusAssign, "+=", 2, 5);
  expect_token(++lexer, komp::TokenType::MinusAssign, "-=", 2, 8);
  expect_token(++lexer, komp::TokenType::AsteriskAssign, "*=", 2, 11);
  expect_token(++lexer, komp::TokenType::SlashAssign, "/=", 2, 14);
  expect_token(++lexer, komp::TokenType::PercentAssign, "%=", 2, 17);
  expect_token(++lexer, komp::TokenType::Increment, "++", 2, 20);
  expect_token(++lexer, komp::TokenType::Decrement, "--", 2, 23);
  expect_token(++lexer, komp::TokenType::Arrow, "->", 2, 26);
  expect_token(++lexer, komp::TokenType::Comma, ",", 2, 29);
  expect_token(++lexer, komp::TokenType::Colon, ":", 2, 31);
  expect_token(++lexer, komp::TokenType::QuestionMark, "?", 2, 33);
  expect_token(++lexer, komp::TokenType::Tilde, "~", 2, 35);
  expect_token(++lexer, komp::TokenType::ShiftRight, ">>", 2, 37);
  expect_token(++lexer, komp::TokenType::ShiftLeft, "<<", 2, 40);

  expect_token(++lexer, komp::TokenType::ShiftLeftAssign, "<<=", 3, 5);
  expect_token(++lexer, komp::TokenType::ShiftRightAssign, ">>=", 3, 9);
  expect_token(++lexer, komp::TokenType::BitwiseAnd, "&", 3, 13);
  expect_token(++lexer, komp::TokenType::BitwiseOr, "|", 3, 15);
  expect_token(++lexer, komp::TokenType::BitwiseXor, "^", 3, 17);
  expect_token(++lexer, komp::TokenType::BitwiseAndAssign, "&=", 3, 19);
  expect_token(++lexer, komp::TokenType::BitwiseOrAssign, "|=", 3, 21);
  expect_token(++lexer, komp::TokenType::BitwiseXorAssign, "^=", 3, 23);

  expect_token(++lexer, komp::TokenType::EndOfFile, "", 4, 3);

  EXPECT_EQ(lexer, komp::end(source_file));
}

TEST(TestLexer, TestIdentifiers) {
  const char* source =
      R"(foo bar baz qux _underscore var123 if else while for return int void)";
  komp::SourceFile source_file("test_input", source);

  auto lexer = komp::begin(source_file);
  expect_token(++lexer, komp::TokenType::Identifier, "foo", 1, 1);
  expect_token(++lexer, komp::TokenType::Identifier, "bar", 1, 5);
  expect_token(++lexer, komp::TokenType::Identifier, "baz", 1, 9);
  expect_token(++lexer, komp::TokenType::Identifier, "qux", 1, 13);
  expect_token(++lexer, komp::TokenType::Identifier, "_underscore", 1, 17);
  expect_token(++lexer, komp::TokenType::Identifier, "var123", 1, 29);

  expect_token(++lexer, komp::TokenType::KIf, "if", 1, 36);
  expect_token(++lexer, komp::TokenType::KElse, "else", 1, 39);
  expect_token(++lexer, komp::TokenType::KWhile, "while", 1, 44);
  expect_token(++lexer, komp::TokenType::KFor, "for", 1, 50);
  expect_token(++lexer, komp::TokenType::KReturn, "return", 1, 54);
  expect_token(++lexer, komp::TokenType::KInt, "int", 1, 61);
  expect_token(++lexer, komp::TokenType::KVoid, "void", 1, 65);

  expect_token(++lexer, komp::TokenType::EndOfFile, "", 1, 69);

  EXPECT_EQ(lexer, komp::end(source_file));
}

TEST(TestLexer, TestLiterals) {
  const char* source = "123 45.67\ntrue false";
  komp::SourceFile source_file("test_input", source);

  auto lexer = komp::begin(source_file);
  expect_token_literal(++lexer, komp::TokenType::Literal, "123", 1, 1,
                       komp::LiteralValue{.intValue = 123});
  expect_token_literal(++lexer, komp::TokenType::Literal, "45.67", 1, 5,
                       komp::LiteralValue{.floatValue = 45.67});
  expect_token_literal(++lexer, komp::TokenType::Literal, "true", 2, 1,
                       komp::LiteralValue{.boolValue = true});
  expect_token_literal(++lexer, komp::TokenType::Literal, "false", 2, 6,
                       komp::LiteralValue{.boolValue = false});

  expect_token(++lexer, komp::TokenType::EndOfFile, "", 2, 11);
  EXPECT_EQ(lexer, komp::end(source_file));
}
