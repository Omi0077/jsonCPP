#ifndef TOKENSLOT_HPP
#define TOKENSLOT_HPP

#include <memory>

#include "./token.hpp"

struct TokenSlot {
  using sTokenPtr = std::shared_ptr<Token>;
  sTokenPtr m_currentToken{};

  bool isEmpty() const { return m_currentToken ? true : false; }
  void insert(std::shared_ptr<Token> ptr) { m_currentToken = ptr; }
  void clear() { m_currentToken = nullptr; }
  sTokenPtr getToken() {
    if (isEmpty()) {
      throw std::runtime_error{"No token in slot."};
    }

    return m_currentToken;
  }
};

#endif