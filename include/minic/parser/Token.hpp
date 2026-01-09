#ifndef MINIC_PARSER_TOKEN_HPP
#define MINIC_PARSER_TOKEN_HPP

namespace minic {
enum class TokenType {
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
}

#endif