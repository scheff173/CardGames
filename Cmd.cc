// header of this module:
#include "Cmd.h"

void Cmd::OpMove::undo() const
{
  const RefDeck refDeckFrom = ptrDeckFrom.lock();
  const RefDeck refDeckTo = ptrDeckTo.lock();
  refDeckTo->moveTo(refDeckTo->end() - n, refDeckTo->end(), *refDeckFrom);
}

void Cmd::OpMove::redo() const
{
  const RefDeck refDeckFrom = ptrDeckFrom.lock();
  const RefDeck refDeckTo = ptrDeckTo.lock();
  refDeckFrom->moveTo(
    refDeckFrom->end() - n, refDeckFrom->end(), *refDeckTo);
}

void Cmd::OpOpen::undo() const
{
  const RefDeck refDeck = ptrDeck.lock();
  for (Card& card : RangeT(refDeck->end() - n, refDeck->end())) {
    card.open = !open;
  }
}

void Cmd::OpOpen::redo() const
{
  const RefDeck refDeck = ptrDeck.lock();
  for (Card& card : RangeT(refDeck->end() - n, refDeck->end())) {
    card.open = open;
  }
}
