#ifndef Q_DECK_H
#define Q_DECK_H

// standard C++ header:
#include <array>
#include <memory>

// Qt header:
#include <QRectF>

// own header:
#include "Deck.h"
#include "QCards.h"

class QDeck;

using RefQDeck = std::shared_ptr<QDeck>;
using PtrQDeck = std::weak_ptr<QDeck>;

class QPainter;

/** a class for a rendering wrapper for a deck.
 *
 * The deck is rendered in reverse order (from end to begin).
 */
class QDeck {

  public:
    /// sub-element of deck which has been hit
    enum class Element {
      None,
      Deck,
      Card,
      /// @todo Tail?
    };
    /// hit description (for find())
    struct Hit {
      /// sub-element of deck which has been hit
      Element what;
      /// index of hit card (if `what == Element::Card`)
      size_t i;
      /// local coordinates in deck
      QPointF qPosLocal;
      /// local coordinates of card in deck
      QPointF qPosCard;
    };

  private:
    /// pointer to the rendered deck
    RefDeck _refDeck;
    /// position of deck
    QPointF _qPos;
    /// offset between consecutive cards
    QPointF _qOffs;
    /// number of cards (from end) to be rendered with offset
    size_t _nOffs;

  public:
    /** constructor.
     *
     * @param refDeck pointer to deck to be wrapped
     * @param qPos position of deck
     * @param qOffs offset between consecutive cards
     * @param nOffs number of cards (from end of deck) to render with offset
     */
    explicit QDeck(
      const RefDeck& refDeck, const QPointF& qPos,
      QPointF qOffs = QPointF(0, 0),
      size_t nOffs = (size_t)-1):
      _refDeck(refDeck), _qPos(qPos), _qOffs(qOffs), _nOffs(nOffs)
    { }

    /** borrowing constructor.
     *
     * @param deck deck to be wrapped
     *        (@a deck must outlive this instance.)
     * @param qPos position of deck
     * @param qOffs offset between consecutive cards
     * @param nOffs number of cards (from end of deck) to apply offset to
     */
    explicit QDeck(
      Deck& deck, const QPointF& qPos,
      QPointF qOffs = QPointF(0, 0),
      size_t nOffs = (size_t)-1):
      QDeck(RefDeck(&deck, [](Deck*) { }), qPos, qOffs, nOffs)
    { }

    virtual ~QDeck() = default;

    QDeck(const QDeck&) = delete;
    QDeck& operator=(const QDeck&) = delete;

  public:
    /** returns deck wrapped in this.
     *
     * @return RefDeck() ... no deck available\n
     *         else ... pointer to wrapped deck
     */
    const RefDeck& get() const { return _refDeck; }

    /** returns position of this deck.
     *
     * @return position of this deck
     */
    const QPointF& getPos() const { return _qPos; }

    /** sets position of this deck.
     *
     * @param qPos new position of this deck
     */
    void setPos(const QPointF& qPos) { _qPos = qPos; }

    /** returns offset between consecutive cards.
     *
     * @return offset between consecutive cards
     */
    const QPointF& getOffs() const { return _qOffs; }

    /** sets offset between consecutive cards.
     *
     * @param qOffs new offset between consecutive cards
     */
    void setOffs(const QPointF& qOffs) { _qOffs = qOffs; }

    /** renders the card deck.
     *
     * @param qPainter the Qt paint context
     * @param cache cache to speed up card painting
     * @param qBrushBg brush to render empty deck with
     * @return rectangle occupied by deck
     */
    QRectF paint(
      QPainter& qPainter, QCards::Cache& cache, const QBrush& qBrushBg);

    /** checks whether a position matches any of the cards on deck.
     *
     * @param qPos position
     * @return hit description
     */
    Hit find(const QPointF& qPos) const;

};

#endif // Q_DECK_H
