#include <fstream>
#include <iostream>
#include <variant>

#include "../includes/tokenizer.hpp"

int main() {

  std::ifstream fd{"sample.json"};

  // std::cout << s.str();

  Tokenizer t{fd};

  try {
    while (1) {
      auto tokenPtr{t.peek()};
      if (tokenPtr->tokenKind() == Token::Kind::EOI) {
        break;
      }
      std::cout << static_cast<int>(tokenPtr->tokenKind()) << ' ';
      std::visit([](const auto &val){
        std::cout << val << ' ';
      }, tokenPtr->payload());
      std::cout << tokenPtr->tokenPosition().line << ' ' << tokenPtr->tokenPosition().column << '\n';

      t.next();
    }
  }
  catch(std::runtime_error e){
    std::cerr << e.what();
  }
  // auto token {t.next()};
  // token = t.next();
  // std::cout << static_cast<int>(token->tokenKind());

  return 0;
}