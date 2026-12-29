#include "GameSpiderette.h"

bool GameSpiderette::DeckAux::canPop(size_t n) const
{
  if (n == 0) return false;
  if (n > size()) return false;
  assert(back().open);
  auto cards = RangeT(rbegin(), n);
  for (auto iter = cards.begin(), iterPrev = iter++, end = cards.end();
    iter != end; iterPrev = iter++) {
    if (!iter->open) return false;
    if (iterPrev->suit != iter->suit) return false;
    if (iterPrev->value + 1 != iter->value) return false;
  }
  return true;
}

bool GameSpiderette::DeckAux::canPush(const Deck& deck, size_t n) const
{
  if (n == 0) return false;
  if (n > deck.size()) return false;
  auto cards = RangeT(deck.rbegin(), n);
  assert([&] {
    for (const Card& card : cards) if (!card.open) return false;
    return true;
  }());
  if (!empty()) {
    assert(back().open);
    if (cards.end()[-1].value + 1 != back().value) return false;
  }
  for (auto iter = cards.begin(), iterPrev = iter++, end = cards.end();
    iter != end; iterPrev = iter++) {
    if (!iter->open) return false;
    if (iterPrev->suit != iter->suit) return false;
    if (iterPrev->value + 1 != iter->value) return false;
  }
  return true;
}

bool GameSpiderette::DeckDst::canPush(const Deck& deck, size_t n) const
{
  if (!empty()) return false;
  if (n == 0) return false;
  if (n > deck.size()) return false;
  auto cards = RangeT(deck.rbegin(), n);
  if (cards.begin()->value != Cards::Ace) return false;
  if (cards.end()[-1].value != Cards::King) return false;
  for (auto iter = cards.begin(), iterPrev = iter++, end = cards.end();
    iter != end; iterPrev = iter++) {
    if (!iter->open) return false;
    if (iterPrev->suit != iter->suit) return false;
    if (iterPrev->value + 1 != iter->value) return false;
  }
  return true;
}

Game::CmdState GameSpiderette::start(uint seed)
{
  Game::start(seed);
  deckTalon.clear();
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

bool GameSpiderette::canDeal(const Deck& deck) const
{
  if (&deck != &deckTalon) return false;
  if (deckTalon.empty()) return false;
  for (const Deck& deck : decksAux) if (deck.empty()) return false;
  return true;
}

Game::CmdState GameSpiderette::deal()
{
  for (Deck& deck : decksAux) {
    if (deckTalon.empty()) break;
    move(deckTalon.shared_from_this(), deck.shared_from_this(), 1);
    open(deck.shared_from_this(), 1, true);
  }
  return getCmdState();
}

Game::CmdState GameSpiderette::move(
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

bool GameSpiderette::canAutoMove(const Deck& deckFrom) const
{
  if (!deckFrom.canPop(Cards::NValues)) return false;
  return std::find_if(decksDst.begin(), decksDst.end(),
    [deckFrom](const Deck& deck) {
    return deck.canPush(deckFrom, Cards::NValues);
  }) != decksDst.end();
}

Game::CmdState GameSpiderette::autoMove(const RefDeck& refDeckFrom)
{
  RefDeck refDeckTo;
  // try to use nicest destination
  if (decksDst[refDeckFrom->back().suit].empty()) {
    refDeckTo = decksDst[refDeckFrom->back().suit].shared_from_this();
  } else {
    refDeckTo
      = std::find_if(decksDst.begin(), decksDst.end(),
        [](const Deck& deck) { return deck.empty(); })
        ->shared_from_this();
  }
  move(refDeckFrom, refDeckTo, Cards::NValues);
  return getCmdState();
}

bool GameSpiderette::done() const
{
  for (const Deck& deck : decksDst) {
    if (deck.empty() || deck.back().value != Cards::Ace) return false;
  }
  return true;
}
