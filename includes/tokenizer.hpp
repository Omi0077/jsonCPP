/*
tokenizer has slot(buffer) for token , which is used for our 1 extra token peek
mechanism
*/

#ifndef TOKENIZER_HPP
#define TOKENIZER_HPP

#include <istream>
// #include <string>
#include <memory>

#include "./token.hpp"
#include "./tokenSlot.hpp"

class Tokenizer {
public:
  Tokenizer(std::istream &stream) : m_stream{stream} {}

  using sTokenPtr = std::shared_ptr<Token>;

  sTokenPtr next();
  sTokenPtr peek();

  friend int advance(Tokenizer &tokenizer);
  friend void skipWS(Tokenizer &tokenizer);

private:
  std::istream &m_stream;
  std::size_t m_row{1};
  std::size_t m_col{1};
  TokenSlot m_tokenSlot{}; // the slot to hold extra token
};

#endif