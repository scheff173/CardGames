// standard C++ header:
#include <cassert>
#include <algorithm>

// own header:
#include <RangeT.h>

// header of this module:
#include "GameKlondike.h"

bool GameKlondike::DeckSrc::canPop(size_t n) const
{
  return !empty() && n == 1;
}

bool GameKlondike::DeckAux::canPop(size_t n) const
{
  if (n == 0) return false;
  if (n > size()) return false;
  auto cards = RangeT(rbegin(), n);
  assert(back().open);
  for (auto iter = cards.begin(), iterPrev = iter++, end = cards.end();
    iter != end; iterPrev = iter++) {
    if (!iter->open) return false;
    if ((iterPrev->suit & 1) == (iter->suit & 1)) return false;
    if (iterPrev->value + 1 != iter->value) return false;
  }
  return true;
}

bool GameKlondike::DeckAux::canPush(const Deck& deck, size_t n) const
{
  if (n == 0) return false;
  if (n > deck.size()) return false;
  auto cards = RangeT(deck.rbegin(), n);
  assert([&] {
    for (const Card& card : cards) if (!card.open) return false;
    return true;
  }());
  if (empty()) {
    if (cards.end()[-1].value != Cards::King) return false;
  } else {
    assert(back().open);
    if (cards.end()[-1].value + 1 != back().value
      || (cards.end()[-1].suit & 1) == (back().suit & 1)) return false;
  }
  for (auto iter = cards.begin(), iterPrev = iter++, end = cards.end();
    iter != end; iterPrev = iter++) {
    if (!iter->open) return false;
    if ((iterPrev->suit & 1) == (iter->suit & 1)) return false;
    if (iterPrev->value + 1 != iter->value) return false;
  }
  return true;
}

bool GameKlondike::DeckDst::canPop(size_t n) const
{
  return !empty() && n == 1;
}

bool GameKlondike::DeckDst::canPush(const Deck& deck, size_t n) const
{
  if (n != 1) return false;
  if (deck.empty() || !deck.back().open) return false;
  return empty() ? deck.back().value == Cards::Ace
    : deck.back().suit == back().suit
      && deck.back().value == back().value + 1;
}

Game::CmdState GameKlondike::start(uint seed)
{
  Game::start(seed);
  deckTalon.clear();
  deckSrc.clear();
  for (Deck& deck : decksAux) deck.clear();
  for (Deck& deck : decksDst) deck.clear();
  deckTalon.fill();
  deckTalon.shuffle(seed);
  for (size_t i = 0, n = decksAux.size(); i < n; ++i) {
    for (Deck& deck : RangeT(decksAux.begin() + i, decksAux.end())) {
      deck.push(deckTalon.pop());
    }
  }
  for (Deck& deck : decksAux) deck.back().open = true;
  return getCmdState();
}

Game::CmdState GameKlondike::deal()
{
  if (deckTalon.empty()) {
    while (!deckSrc.empty()) {
      Game::move(deckSrc.shared_from_this(),
        deckTalon.shared_from_this(), 1);
    }
    Game::open(deckTalon.shared_from_this(), deckTalon.size(), false);
  } else {
    const size_t n = std::min<size_t>(3, deckTalon.size());
    for (size_t i = n; i > 0; --i) {
      move(deckTalon.shared_from_this(), deckSrc.shared_from_this(), 1);
    }
    open(deckSrc.shared_from_this(), n, true);
  }
  return getCmdState();
}

bool GameKlondike::canDeal(const Deck& deck) const
{
  return &deck == &deckTalon;
}

Game::CmdState GameKlondike::move(
  const RefDeck& refDeckFrom, const RefDeck& refDeckTo, size_t n)
{
  Game::move(refDeckFrom, refDeckTo, n);
  if (std::find_if(decksAux.begin(), decksAux.end(),
    [refDeckFrom](const Deck& deck) {
      return &deck == refDeckFrom.get();
    }) != decksAux.end()) {
    if (!refDeckFrom->empty() && !refDeckFrom->back().open) {
      open(refDeckFrom, 1, true);
    }
  }
  return getCmdState();
}

bool GameKlondike::canAutoMove(const Deck& deckFrom) const
{
  if (!deckFrom.canPop(1)) return false;
  return std::find_if(decksDst.begin(), decksDst.end(),
    [deckFrom](const Deck& deck) {
    return deck.canPush(deckFrom, 1);
  }) != decksDst.end();
}

Game::CmdState GameKlondike::autoMove(const RefDeck& refDeckFrom)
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

bool GameKlondike::done() const
{
  for (const Deck& deck : decksDst) {
    if (deck.empty() || deck.back().value != Cards::King) return false;
  }
  return true;
}
