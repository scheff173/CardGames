#ifndef GAME_H
#define GAME_H

// standard C++ headers:
#include <vector>

// own header:
#include "Cmd.h"
#include "Utils.h"

class Game {

  public:
    struct CmdState { bool undo, redo, done; };

  private:
    std::vector<Cmd> _cmdsDone;
    std::vector<Cmd> _cmdsUndone;
    bool _done = true;

  public:
    Game() = default;
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    bool isDone() const { return _done; }

    CmdState getCmdState() const
    {
      return {
        !_done && !_cmdsDone.empty(),
        !_done && !_cmdsUndone.empty(),
        _done
      };
    }

    virtual CmdState start(uint seed);

    /** checks whether a certain deck can be used to deal.
     *
     * @param deck the deck to check
     * @return `true` ... confirmed\n
     *         `false` ... denied
     */
    virtual bool canDeal(const Deck& deck) const = 0;

    virtual CmdState deal() = 0;

    CmdState undo();

    CmdState redo();

    void makeCmd()
    {
      if (_cmdsDone.empty() || !_cmdsDone.back().empty()) {
        _cmdsDone.emplace_back();
      }
    }

    virtual CmdState move(
      const RefDeck& refDeckFrom, const RefDeck& refDeckTo, size_t n);

    CmdState open(const RefDeck& refDeck, size_t n, bool open);

    virtual bool canAutoMove(const Deck& deck) const { return false; }

    virtual CmdState autoMove(const RefDeck& refDeck)
    {
      return getCmdState();
    }

    virtual bool done() const = 0;

};

#endif // GAME_H
