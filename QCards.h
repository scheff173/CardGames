#ifndef Q_CARDS_H
#define Q_CARDS_H

// standard C++ header:
#include <array>

// Qt header:
#include <QtGlobal>
#include <QBrush>
#include <QPen>
#include <QPixmap>
#include <QPoint>
#include <QSize>

// own header:
#include "Cards.h"

class QPainter;

namespace QCards {

extern inline const qreal w = 80; // width
extern inline const qreal h = 120; // height
extern inline const qreal r = 20; // corner radius
extern inline const qreal sizeFont = 14;

extern inline const QSizeF qSize(w, h);

/** cached cards
 *
 * The cache is filled in the paint functions of this class
 * but has to be managed outside.
 * This allows to share a cache between decks.
 */
struct Cache {
  /// scale factor used in paint
  qreal scale = 1.0;
  /// cache for open cards
  std::array<QPixmap, Cards::NSuits * Cards::NValues> qPixmapsCards;
  /// cache for closed cards
  QPixmap qPixmapCardsBack;

  void reset(qreal scale)
  {
    this->scale = scale;
    for (QPixmap& qPixmap : qPixmapsCards) qPixmap = QPixmap();
    qPixmapCardsBack = QPixmap();
  }

  QPixmap makeQPixmap()
  {
    QPixmap qPixmap((int)std::ceil(w * scale), (int)std::ceil(h * scale));
    qPixmap.fill(QColor(0, 0, 0, 0));
    return qPixmap;
  }
};

QRectF paintBg(
  QPainter& qPainter, const QPointF& qPos,
  const QPen& qPen = QPen(Qt::black),
  const QBrush& qBrush = QBrush(Qt::white));

QRectF paint(
  QPainter& qPainter, Cache& cache, const QPointF& qPos,
  Cards::Suit suit, Cards::Value value);

QRectF paintBack(QPainter& qPainter, Cache& cache, const QPointF& qPos);

} // namespace QCards

inline QRectF paint(
  QPainter& qPainter, QCards::Cache& cache,
  const QPointF& qPos, const Card& card)
{
  return card.open
    ? QCards::paint(qPainter, cache, qPos, card.suit, card.value)
    : QCards::paintBack(qPainter, cache, qPos);
}

#endif // Q_CARDS_H
