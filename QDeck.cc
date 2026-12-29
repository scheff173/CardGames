
// own header:
#include "RangeT.h"

// header of this module:
#include "QDeck.h"

QRectF QDeck::paint(
  QPainter& qPainter, QCards::Cache& cache, const QBrush& qBrushBg)
{
  if (!_refDeck) return QRectF();
  Deck& deck = *_refDeck;
  const size_t n = deck.size();
  QPointF qPos = _qPos;
  if (!n) return QCards::paintBg(qPainter, qPos, Qt::NoPen, qBrushBg);
  const size_t nOffs = std::min(n, _nOffs);
  QRectF qRect(qPos, QSizeF());
  for (const Card& card : RangeT(deck.end() - nOffs, nOffs)) {
    qRect = qRect.united(::paint(qPainter, cache, qPos, card));
    qPos += _qOffs;
  }
  return qRect;
}

QDeck::Hit QDeck::find(const QPointF& qPos) const
{
  Hit hit { Element::None, 0, qPos - _qPos };
  if (!_refDeck) return hit; // failed
  Deck& deck = *_refDeck;
  const size_t n = deck.size();
  if (!n) {
    if (hit.qPosLocal.x() >= 0 && hit.qPosLocal.y() >= 0
      && hit.qPosLocal.x() < QCards::w && hit.qPosLocal.y() < QCards::h) {
      hit.what = Element::Deck;
      hit.qPosCard = QPointF(0, 0);
    }
    return hit;
  }
  const size_t nOffs = std::min(n, _nOffs);
  hit.i = n;
  hit.qPosCard = nOffs * _qOffs;
  for (const Card& card : RangeT(deck.rbegin(), nOffs)) {
    --hit.i; hit.qPosCard -= _qOffs;
    if (hit.qPosLocal.x() >= hit.qPosCard.x()
      && hit.qPosLocal.y() >= hit.qPosCard.y()
      && hit.qPosLocal.x() < hit.qPosCard.x() + QCards::w
      && hit.qPosLocal.y() < hit.qPosCard.y() + QCards::h) {
      hit.what = Element::Card;
      break;
    }
  }
  return hit;
}