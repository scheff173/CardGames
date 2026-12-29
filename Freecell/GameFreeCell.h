#ifndef GAME_FREE_CELL_H
#define GAME_FREE_CELL_H

// standard C++ header:
#include <array>

// own header:
#include "Deck.h"
#include "Game.h"

struct GameFreeCell: Game {

  struct DeckTmp: Deck {

    virtual bool canPop(size_t n) const override;

    virtual bool canPush(const Deck& deck, size_t n) const override;

  };

  struct DeckAux: Deck {

    virtual bool canPop(size_t n) const override;

    virtual bool canPush(const Deck& deck, size_t n) const override;

  };

  struct DeckDst: Deck {

    virtual bool canPop(size_t n) const override;

    virtual bool canPush(const Deck& deck, size_t n) const override;

  };

  std::array<DeckAux, 8> decksAux;
  std::array<DeckTmp, 4> decksTmp;
  std::array<DeckDst, 4> decksDst;

  GameFreeCell() = default;

  virtual CmdState start(uint seed) override;

  // unused:
  virtual bool canDeal(const Deck& deck) const override { return false; }

  // unused:
  virtual CmdState deal() override { return { false, false, false }; }

#if 0 // UNUSED
  virtual CmdState move(
    const RefDeck& refDeckFrom, const RefDeck& refDeckTo, size_t n)
    override;
#endif // 0

  virtual bool canAutoMove(const Deck& deck) const override;

  virtual CmdState autoMove(const RefDeck& refDeck) override;

  virtual bool done() const override;

};

#endif // GAME_FREE_CELL_H
