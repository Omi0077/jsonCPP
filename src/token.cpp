#include "../includes/token.hpp"

Token::Kind Token::tokenKind() const
{
  return m_tokenKind;
}

Token::Payload Token::payload() const
{
  return m_payload;
}

Position Token::tokenPosition() const
{
  return m_tokenPosition;
}