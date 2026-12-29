#ifndef CMD_H
#define CMD_H

// standard C++ header:
#include <memory>

// own header:
#include "RangeT.h"
#include "Deck.h"

class Cmd {

  private:
    struct Op {
      virtual ~Op() = default;

      virtual void undo() const = 0;
      virtual void redo() const = 0;
    };
    using RefOp = std::unique_ptr<Op>;

    struct OpMove: Op {
      const PtrDeck ptrDeckFrom;
      const PtrDeck ptrDeckTo;
      const size_t n;

      OpMove(
        const RefDeck& refDeckFrom, const RefDeck& refDeckTo, size_t n):
        ptrDeckFrom(refDeckFrom), ptrDeckTo(refDeckTo), n(n)
      { }

      virtual void undo() const override;
      virtual void redo() const override;
    };

    struct OpOpen: Op {
      const PtrDeck ptrDeck;
      const size_t n;
      const bool open;

      OpOpen(const RefDeck& refDeck, size_t n, bool open):
        ptrDeck(refDeck), n(n), open(open)
      { }

      virtual void undo() const override;
      virtual void redo() const override;
    };

  private:
    std::vector<RefOp> _refOps;

  public:
    Cmd() = default;

    Cmd(const Cmd&) = delete;
    Cmd& operator=(const Cmd&) = delete;

    Cmd(Cmd&&) noexcept = default;
    Cmd& operator=(Cmd&&) = default;

    bool empty() const { return _refOps.empty(); }

    void move(
      const RefDeck& refDeckFrom, const RefDeck& refDeckTo, size_t n)
    {
      _refOps.push_back(RefOp(new OpMove(refDeckFrom, refDeckTo, n)));
    }

    void open(const RefDeck& refDeck, size_t n, bool open)
    {
      _refOps.push_back(RefOp(new OpOpen(refDeck, n, open)));
    }

    void undo() const
    {
      for (const RefOp& refOp : RangeT(_refOps.rbegin(), _refOps.rend())) {
        refOp->undo();
      }
    }

    void redo() const
    {
      for (const RefOp& refOp : _refOps) refOp->redo();
    }
};

#endif // CMD_H
