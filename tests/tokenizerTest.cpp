#include <iostream>
#include <sstream>

#include "../includes/tokenizer.hpp"

int main() {

  std::string sampleJSON{R"({
  "orderId": "ORD-10492",
  "isPaid": true,
  "itemCount": 2,
  "totalAmount": 1499.50,
  "discountCode": null,
  "customer": {
    "name": "Ananya Mohanty",
    "email": "ananya.mohanty@example.com",
    "address": {
      "city": "Bhubaneswar",
      "state": "Odisha",
      "postalCode": "751001"
    }
  },
  "items": [
    {
      "sku": "BOOK-101",
      "title": "Modern C++ Guide",
      "quantity": 1,
      "price": 799.50
    },
    {
      "sku": "KB-204",
      "title": "Mechanical Keyboard",
      "quantity": 1,
      "price": 700.00
    }
  ]
}
)"};

  std::stringstream s{sampleJSON};

  // std::cout << s.str();
  
  Tokenizer t{s};
  auto token {t.next()}; 
  std::cout << static_cast<int>(token->tokenKind());

  return 0;
}