#include "../includes/tokenizer.hpp"

#include <format>
#include <stdexcept>

Tokenizer::sTokenPtr Tokenizer::next() {

  if (m_tokenSlot.isEmpty()) {
    Token::Payload payload{};
    Token::Kind tokenKind{};
    Position tokenPosition{};

    skipWS(*this); // igonore leading WS

    tokenPosition = {static_cast<int>(m_row), static_cast<int>(m_col)};

    char ch = m_stream.peek();
    if (ch == std::char_traits<char>::eof()) {
      tokenKind = Token::Kind::EOI;
      // cant use make_shared as Token has private constructor
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == '{') {
      tokenKind = Token::Kind::openingBrace;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == '}') {
      tokenKind = Token::Kind::closingBrace;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == '[') {
      tokenKind = Token::Kind::openingBracket;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == ']') {
      tokenKind = Token::Kind::closingBracket;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == ':') {
      tokenKind = Token::Kind::colon;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == ',') {
      tokenKind = Token::Kind::comma;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    }
    /*
     when starting with an alphabet that is without "" it has to be a keyword
     which are true, false, null
    */
    else if (std::isalpha(ch)) {
      std::string value{};
      // using combo of peek and get/advance
      while (m_stream.peek() != std::char_traits<char>::eof() &&
             std::isalnum(m_stream.peek())) {
        value += static_cast<char>(advance(*this));
      }
      // case null
      if (value == "null") {
        tokenKind = Token::Kind::lNull;
        // not making extra copies
        m_tokenSlot.insert(
            Tokenizer::sTokenPtr{new Token{tokenKind, value, tokenPosition}});
        return m_tokenSlot.getToken();
      } else if (value == "true") {
        tokenKind = Token::Kind::lTrue;
        m_tokenSlot.insert(
            Tokenizer::sTokenPtr{new Token{tokenKind, value, tokenPosition}});
        return m_tokenSlot.getToken();
      } else if (value == "false") {
        tokenKind = Token::Kind::lFalse;
        m_tokenSlot.insert(
            Tokenizer::sTokenPtr{new Token{tokenKind, value, tokenPosition}});
        return m_tokenSlot.getToken();
      } else {
        throw std::runtime_error{std::format(
            "[Ln {}, Col{}] : unknown keyword other than null, true, false",
            tokenPosition.line, tokenPosition.column)};
      }
    }
    /*
    when starting with a " and also ending with a " its a string type
    */
    else if (ch == '"') {
      std::string value{};
      // read till ending '"'
      while (m_stream.peek() != std::char_traits<char>::eof() &&
             m_stream.peek() != '"' && std::isalnum(m_stream.peek())) {
        value += static_cast<char>(advance(*this));
      }

      // advance to consume ending '"'
      advance(*this);

      tokenKind = Token::Kind::string;
      m_tokenSlot.insert(sTokenPtr{new Token{tokenKind, value, tokenPosition}});
      return m_tokenSlot.getToken();
    }
    /*
    when starting with a number it can either be int or float
    */
    else if (std::isdigit(ch) || ch == '-') {
      std::string numStr{};
      bool hasDecimal{false};

      if (ch == '-') {
        numStr += static_cast<char>(advance(*this));
      }

      while (m_stream.peek() != std::char_traits<char>::eof() &&
             (std::isdigit(m_stream.peek()) || m_stream.peek() == '.')) {
        if (m_stream.peek() == '.' && !hasDecimal) {
          hasDecimal = true;
        }
        numStr += static_cast<char>(advance(*this));
      }

      tokenKind =
          hasDecimal ? Token::Kind::numberFloat : Token::Kind::numberInt;
      payload = hasDecimal ? std::stod(numStr) : std::stoi(numStr);
      m_tokenSlot.insert(
          sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    }

    else {
      throw std::runtime_error(
          std::format("[Ln {}, Col{}] : unknown char read.", tokenPosition.line,
                      tokenPosition.column));
    }
  } else {
    sTokenPtr token{m_tokenSlot.getToken()};
    m_tokenSlot.clear();
    return token;
  }
}

Tokenizer::sTokenPtr Tokenizer::peek() {

  if (m_tokenSlot.isEmpty()) {
    Token::Payload payload{};
    Token::Kind tokenKind{};
    Position tokenPosition{};

    skipWS(*this); // igonore leading WS

    tokenPosition = {static_cast<int>(m_row), static_cast<int>(m_col)};

    char ch = m_stream.peek();
    if (ch == std::char_traits<char>::eof()) {
      tokenKind = Token::Kind::EOI;
      // cant use make_shared as Token has private constructor
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == '{') {
      tokenKind = Token::Kind::openingBrace;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == '}') {
      tokenKind = Token::Kind::closingBrace;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == '[') {
      tokenKind = Token::Kind::openingBracket;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == ']') {
      tokenKind = Token::Kind::closingBracket;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == ':') {
      tokenKind = Token::Kind::colon;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    } else if (ch == ',') {
      tokenKind = Token::Kind::comma;
      payload = static_cast<char>(advance(*this));
      m_tokenSlot.insert(
          Tokenizer::sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    }
    /*
     when starting with an alphabet that is without "" it has to be a keyword
     which are true, false, null
    */
    else if (std::isalpha(ch)) {
      std::string value{};
      // using combo of peek and get/advance
      while (m_stream.peek() != std::char_traits<char>::eof() &&
             std::isalnum(m_stream.peek())) {
        value += static_cast<char>(advance(*this));
      }
      // case null
      if (value == "null") {
        tokenKind = Token::Kind::lNull;
        // not making extra copies
        m_tokenSlot.insert(
            Tokenizer::sTokenPtr{new Token{tokenKind, value, tokenPosition}});
        return m_tokenSlot.getToken();
      } else if (value == "true") {
        tokenKind = Token::Kind::lTrue;
        m_tokenSlot.insert(
            Tokenizer::sTokenPtr{new Token{tokenKind, value, tokenPosition}});
        return m_tokenSlot.getToken();
      } else if (value == "false") {
        tokenKind = Token::Kind::lFalse;
        m_tokenSlot.insert(
            Tokenizer::sTokenPtr{new Token{tokenKind, value, tokenPosition}});
        return m_tokenSlot.getToken();
      } else {
        throw std::runtime_error{std::format(
            "[Ln {}, Col{}] : unknown keyword other than null, true, false",
            tokenPosition.line, tokenPosition.column)};
      }
    }
    /*
    when starting with a " and also ending with a " its a string type
    */
    else if (ch == '"') {
      std::string value{};
      // read till ending '"'
      while (m_stream.peek() != std::char_traits<char>::eof() &&
             m_stream.peek() != '"' && std::isalnum(m_stream.peek())) {
        value += static_cast<char>(advance(*this));
      }

      // advance to consume ending '"'
      advance(*this);

      tokenKind = Token::Kind::string;
      m_tokenSlot.insert(sTokenPtr{new Token{tokenKind, value, tokenPosition}});
      return m_tokenSlot.getToken();
    }
    /*
    when starting with a number it can either be int or float
    */
    else if (std::isdigit(ch) || ch == '-') {
      std::string numStr{};
      bool hasDecimal{false};

      if (ch == '-') {
        numStr += static_cast<char>(advance(*this));
      }

      while (m_stream.peek() != std::char_traits<char>::eof() &&
             (std::isdigit(m_stream.peek()) || m_stream.peek() == '.')) {
        if (m_stream.peek() == '.' && !hasDecimal) {
          hasDecimal = true;
        }
        numStr += static_cast<char>(advance(*this));
      }

      tokenKind =
          hasDecimal ? Token::Kind::numberFloat : Token::Kind::numberInt;
      payload = hasDecimal ? std::stod(numStr) : std::stoi(numStr);
      m_tokenSlot.insert(
          sTokenPtr{new Token{tokenKind, payload, tokenPosition}});
      return m_tokenSlot.getToken();
    }

    else {
      throw std::runtime_error(
          std::format("[Ln {}, Col{}] : unknown char read.", tokenPosition.line,
                      tokenPosition.column));
    }
  } else {
    // sTokenPtr token{m_tokenSlot.getToken()};
    // m_tokenSlot.clear(); we dont clear in this case
    return m_tokenSlot.getToken();
  }
}

int advance(Tokenizer &tokenizer) {
  char ch = tokenizer.m_stream.get();
  if (ch == '\n') {
    tokenizer.m_row++;
    tokenizer.m_col = 1;
  } else if (ch != std::char_traits<char>::eof()) {
    tokenizer.m_col++;
  }
  return ch;
}

void skipWS(Tokenizer &tokenizer) {
  while (true) {
    char ch = tokenizer.m_stream.peek();
    if (ch == std::char_traits<char>::eof() || !std::isspace(ch)) {
      break;
    }
    advance(tokenizer);
  }
}