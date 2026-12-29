#ifndef GAME_SPIDERETTE_H
#define GAME_SPIDERETTE_H

// standard C++ header:
#include <array>

// own header:
#include "Deck.h"
#include "Game.h"

struct GameSpiderette: Game {

  struct DeckAux: Deck {

    virtual bool canPop(size_t n) const override;

    virtual bool canPush(const Deck& deck, size_t n) const override;

  };

  struct DeckDst: Deck {

    virtual bool canPush(const Deck& deck, size_t n) const override;

  };

  Deck deckTalon;
  std::array<DeckAux, 7> decksAux;
  std::array<DeckDst, 4> decksDst;

  GameSpiderette() = default;

  virtual CmdState start(uint seed) override;

  virtual bool canDeal(const Deck& deck) const override;

  virtual CmdState deal() override;

  virtual CmdState move(
    const RefDeck& refDeckFrom, const RefDeck& refDeckTo, size_t n)
    override;

  virtual bool canAutoMove(const Deck& deck) const override;

  virtual CmdState autoMove(const RefDeck& refDeck) override;

  virtual bool done() const override;

};

#endif // GAME_SPIDERETTE_H
