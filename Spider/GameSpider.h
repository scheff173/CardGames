#ifndef GAME_SPIDER_H
#define GAME_SPIDER_H

// standard C++ header:
#include <array>

// own header:
#include "Deck.h"
#include "Game.h"

struct GameSpider: Game {

  struct DeckAux: Deck {

    virtual bool canPop(size_t n) const override;

    virtual bool canPush(const Deck& deck, size_t n) const override;

  };

  struct DeckDst: Deck {

    virtual bool canPush(const Deck& deck, size_t n) const override;

  };

  Deck deckTalon;
  std::array<DeckAux, 10> decksAux;
  std::array<DeckDst, 8> decksDst;

  GameSpider() = default;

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

#endif // GAME_SPIDER_H
