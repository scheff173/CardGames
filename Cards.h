#ifndef CARDS_H
#define CARDS_H

// own header:
#include <Utils.h>

namespace Cards {

enum Suit {
  Heart, Spade, Diamond, Club,
  NSuits,
  // bit masks
  Red = 0, Black = 1
};

enum Value {
  Ace, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9, Num10,
  Jack, Queen, King, NValues
};

} // namespace Cards

struct CardValue {
  Cards::Suit suit;
  Cards::Value value;
};

inline CardValue fromIndex(uint card)
{
  return {
    (Cards::Suit)(card / Cards::NValues),
    (Cards::Value)(card % Cards::NValues)
  };
}

struct Card: CardValue {
  bool open = false;
};

inline uint toIndex(Cards::Suit suit, Cards::Value value)
{
  return suit * Cards::NValues + value;
}

inline uint toIndex(CardValue card)
{
  return toIndex(card.suit, card.value);
}

#endif // CARDS_H
