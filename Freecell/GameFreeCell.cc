// standard C++ header:
#include <cassert>
#include <algorithm>
#include <span>

// own header:
#include <RangeT.h>

// header of this module:
#include "GameFreeCell.h"

bool GameFreeCell::DeckTmp::canPop(size_t n) const
{
  return !empty() && n == 1;
}

bool GameFreeCell::DeckTmp::canPush(const Deck& deck, size_t n) const
{
  return empty() && n == 1;
}

bool GameFreeCell::DeckAux::canPop(size_t n) const
{
  return !empty() && n == 1; /// @todo
}

bool GameFreeCell::DeckAux::canPush(const Deck& deck, size_t n) const
{
  if (n != 1) return false; /// @todo
  if (deck.empty()) return false;
  return empty()
    || (deck.back().suit & 1) != (back().suit & 1)
    && deck.back().value + 1 == back().value;
}

bool GameFreeCell::DeckDst::canPop(size_t n) const
{
  return !empty() && n == 1;
}

bool GameFreeCell::DeckDst::canPush(const Deck& deck, size_t n) const
{
  if (n != 1) return false; /// @todo
  if (deck.empty()) return false;
  return empty()
    ? deck.back().value == Cards::Ace
    : deck.back().suit == back().suit
      && deck.back().value == back().value + 1;
}

Game::CmdState GameFreeCell::start(uint seed)
{
  Game::start(seed);
  for (Deck& deck : decksAux) deck.clear();
  for (Deck& deck : decksTmp) deck.clear();
  for (Deck& deck : decksDst) deck.clear();
  Deck deckTalon;
  const uint nCards = Cards::NSuits * Cards::NValues;
  for (uint i = 0, n = nCards; i < n; ++i) {
    deckTalon.push({ fromIndex(i % nCards), false });
  }
  deckTalon.shuffle(seed);
  for (uint i = 0; i < 6; ++i) {
    for (Deck& deck : decksAux) {
      deck.push(deckTalon.pop());
      deck.back().open = true;
    }
  }
  for (Deck& deck : std::span(decksAux.data(), 4)) {
    deck.push(deckTalon.pop());
    deck.back().open = true;
  }
  return getCmdState();
}

bool GameFreeCell::canAutoMove(const Deck& deckFrom) const
{
  if (!deckFrom.canPop(1)) return false;
  return std::find_if(decksDst.begin(), decksDst.end(),
    [deckFrom](const Deck& deck) {
    return deck.canPush(deckFrom, 1);
  }) != decksDst.end();
}

Game::CmdState GameFreeCell::autoMove(const RefDeck& refDeckFrom)
{
  RefDeck refDeckTo;
  if (refDeckFrom->back().value == Cards::Ace) {
    // try to use nicest destination
    if (decksDst[refDeckFrom->back().suit].empty()) {
      refDeckTo = decksDst[refDeckFrom->back().suit].shared_from_this();
    } else {
      refDeckTo
        = std::find_if(decksDst.begin(), decksDst.end(),
          [](const Deck& deck) { return deck.empty(); })
          ->shared_from_this();
    }
  } else {
    refDeckTo
      = std::find_if(decksDst.begin(), decksDst.end(),
        [refDeckFrom](const Deck& deck) {
          return !deck.empty()
            && deck.back().suit == refDeckFrom->back().suit
            && deck.back().value + 1 == refDeckFrom->back().value;
        })->shared_from_this();
  }
  move(refDeckFrom, refDeckTo, 1);
  return getCmdState();
}

bool GameFreeCell::done() const
{
  for (const Deck& deck : decksDst) {
    if (deck.empty() || deck.back().value != Cards::King) return false;
  }
  return true;
}
