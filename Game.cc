// header of this module:
#include "Game.h"

Game::CmdState Game::start(uint)
{
  _cmdsDone.clear();
  _cmdsUndone.clear();
  _done = false;
  return getCmdState();
}

Game::CmdState Game::undo()
{
  if (_done || _cmdsDone.empty()) return getCmdState();
  _cmdsDone.back().undo();
  _cmdsUndone.push_back(std::move(_cmdsDone.back()));
  _cmdsDone.pop_back();
  return getCmdState();
}

Game::CmdState Game::redo()
{
  if (_done || _cmdsUndone.empty()) return getCmdState();
  _cmdsUndone.back().redo();
  _cmdsDone.push_back(std::move(_cmdsUndone.back()));
  _cmdsUndone.pop_back();
  return getCmdState();
}

Game::CmdState Game::move(
  const RefDeck& refDeckFrom, const RefDeck& refDeckTo, size_t n)
{
  if (_done) return getCmdState();
  assert(_cmdsDone.size());
  refDeckFrom->moveTo(
    refDeckFrom->end() - n, refDeckFrom->end(), *refDeckTo);
  _cmdsDone.back().move(refDeckFrom, refDeckTo, n);
  _done = done();
  return getCmdState();
}

Game::CmdState Game::open(const RefDeck& refDeck, size_t n, bool open)
{
  if (_done) return getCmdState();
  assert(_cmdsDone.size());
  for (Card& card : RangeT(refDeck->end() - n, refDeck->end())) {
    assert(card.open != open);
    card.open = open;
  }
  _cmdsDone.back().open(refDeck, n, open);
  _done = done();
  return getCmdState();
}
