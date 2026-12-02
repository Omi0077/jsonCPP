#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <string>
#include <variant>

#include "./position.hpp"

class Token {
public:
  enum class Kind {
    error_default,
    openingBrace,
    closingBrace,
    openingBracket,
    closingBracket,
    colon,
    comma,
    string,
    numberInt,
    numberFloat,
    lTrue,
    lFalse,
    lNull,
    EOI,
  };

  using Payload = std::variant<std::string, int, double>;
  // using Payload = std::variant<std::string, int, double, std::monostate>;

  Kind tokenKind() const;
  Payload payload() const;
  Position tokenPosition() const;

  friend class Tokenizer;

private:
  Token(Kind kind, Payload payload, Position tokenPosition)
      : m_tokenKind{kind}, m_payload{payload}, m_tokenPosition{tokenPosition} {}
  Token(Kind kind, Position tokenPosition)
      : m_tokenKind{kind}, m_tokenPosition{tokenPosition} {}

  Kind m_tokenKind{};
  Payload m_payload{};
  Position m_tokenPosition{};
};

#endif