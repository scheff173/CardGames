// standard C++ header:
#include <algorithm>
#include <numeric>
#include <random>

// header of this module:
#include "Deck.h"

void Deck::fill(bool open)
{
  _cards.resize(Cards::NSuits * Cards::NValues);
  struct CardCounter {
    uint i = 0;
    const bool open;

    CardCounter(bool open): open(open) { }
    operator Card() const { return { fromIndex(i), open }; }
    CardCounter& operator++() { ++i; return *this; }
  };
  std::iota(_cards.begin(), _cards.end(), CardCounter(open));
}

void Deck::shuffle(uint seed)
{
  std::mt19937 prng(seed);
  std::shuffle(_cards.begin(), _cards.end(), prng);
}
