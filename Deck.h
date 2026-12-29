#ifndef DECK_H
#define DECK_H

// standard C++ header:
#include <functional>
#include <memory>
#include <vector>

// own header:
#include "Cards.h"

class Deck: public std::enable_shared_from_this<Deck> {

  // types:
  public:
    using iterator = std::vector<Card>::iterator;
    using const_iterator = std::vector<Card>::const_iterator;
    using reverse_iterator = std::vector<Card>::reverse_iterator;
    using const_reverse_iterator
      = std::vector<Card>::const_reverse_iterator;

  // variables:
  private:
    /// cards on deck
    std::vector<Card> _cards;

  // methods:
  public:
    /// default constructor.
    Deck() = default;

    bool empty() const { return _cards.empty(); }

    size_t size() const { return _cards.size(); }

    iterator begin() { return _cards.begin(); }
    const_iterator begin() const { return _cards.begin(); }

    iterator end() { return _cards.end(); }
    const_iterator end() const { return _cards.end(); }

    reverse_iterator rbegin() { return _cards.rbegin(); }
    const_reverse_iterator rbegin() const { return _cards.rbegin(); }

    reverse_iterator rend() { return _cards.rend(); }
    const_reverse_iterator rend() const { return _cards.rend(); }

    Card& back() { return _cards.back(); }
    const Card& back() const { return _cards.back(); }

    /** pushes a card to stack.
     *
     * @param card the card
     */
    void push(Card card) { _cards.push_back(card); }

    /** pops a card from stack.
     *
     * @return the card
     */
    Card pop()
    {
      const Card card = _cards.back(); _cards.pop_back(); return card;
    }

    /** moves cards from this deck to another.
     *
     * @tparam Iter iterator type
     * @param first start iterator
     * @param last end iterator
     * @param deck destination deck
     */
    template <class Iter>
    void moveTo(Iter first, Iter last, Deck& deck)
    {
      for (Iter iter = first; iter != last; ++iter) {
        deck.push(*iter);
      }
      _cards.erase(first, last);
    }

    /** moves cards from this deck to another.
     *
     * @param deck destination deck
     */
    void moveTo(Deck& deck) { moveTo(begin(), end(), deck); }

    /// clears deck.
    void clear() { _cards.clear(); }

    /** fills stack with all cards.
     *
     * @param open flag: `true` ... cards initially open
     */
    void fill(bool open = false);

    /** shuffles cards in stack.
     *
     * @param seed the seed for random number generator
     */
    void shuffle(uint seed);

    /** checks whether a certain set of cards can be popped.
     *
     * @param n number of cards to pop (from end)
     * @return `true` ... confirmed\n
     *         `false` ... denied
     */
    virtual bool canPop(size_t n) const { return false; }

    /** checks whether a certain set of cards can be pushed.
     *
     * @param deck the deck to move cards from
     * @param n number of cards to push (from end of @a deck)
     * @return `true` ... confirmed\n
     *         `false` ... denied
     */
    virtual bool canPush(const Deck& deck, size_t n) const { return false; }
};

using PtrDeck = std::weak_ptr<Deck>;
using RefDeck = std::shared_ptr<Deck>;

#endif // DECK_H
