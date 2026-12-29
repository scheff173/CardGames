
#include <QPainter>

#include <QCards.h>

namespace QCards {

namespace {

const char *glyphSuits[Cards::NSuits] = {
  "\xe2\x99\xa5", // Heart
  "\xe2\x99\xa0", // Spade
  "\xe2\x99\xa6", // Diamond
  "\xe2\x99\xa3"  // Club
};

const char *glyphValues[Cards::NValues] = {
  "A", // "\xef\xbc\xa1", // Ace
  "2", // "\xef\xbc\x92", // Num2
  "3", // "\xef\xbc\x93", // Num3
  "4", // "\xef\xbc\x94", // Num4
  "5", // "\xef\xbc\x95", // Num5
  "6", // "\xef\xbc\x96", // Num6
  "7", // "\xef\xbc\x97", // Num7
  "8", // "\xef\xbc\x98", // Num8
  "9", // "\xef\xbc\x99", // Num9
  "10", // Num10
  "J", // "\xef\xbc\xaa", // Jack
  "Q", // "\xef\xbc\xb1", // Queen
  "K", // "\xef\xbc\xab", // King
};

const QColor qColorBlack(Qt::black);
const QColor qColorRed = QColor(Qt::red).darker(125);

QRectF paint(
  QPainter& qPainter, qreal scale, const QPointF& qPos,
  const QPixmap& qPixmap)
{
  const QTransform qMatOld = qPainter.transform();
  qPainter.scale(1 / scale, 1 / scale); // revert scaling
  qPainter.drawPixmap(qPos * scale, qPixmap);
  qPainter.setTransform(qMatOld);
  return QRectF(qPos, qSize);
}

} // namespace

QRectF paintBg(
  QPainter& qPainter, const QPointF& qPos,
  const QPen& qPen, const QBrush& qBrush)
{
  const QRectF qRect(qPos, qSize);
  qPainter.setPen(qPen);
  qPainter.setBrush(qBrush);
  qPainter.drawRoundedRect(qRect, r, r * w / h, Qt::RelativeSize);
  return qRect;
}

QRectF paint(
  QPainter& qPainter, Cache& cache, const QPointF& qPos,
  Cards::Suit suit, Cards::Value value)
{
  const QPixmap& qPixmap = cache.qPixmapsCards[toIndex(suit, value)];
  if (qPixmap.isNull()) {
    QPainter& qPainter_ = qPainter;
    QPixmap qPixmap = cache.makeQPixmap();
    { QPainter qPainter(&qPixmap);
      qPainter.setRenderHint(QPainter::Antialiasing);
      qPainter.setRenderHint(QPainter::TextAntialiasing);
      qPainter.scale(cache.scale, cache.scale);
      const QRectF qRect = paintBg(qPainter, QPointF(0, 0));
      qPainter.translate(qSize.width() / 2, qSize.height() / 2);
      // values and suits in corners
      const QString qValue = QString::fromUtf8(glyphValues[value]);
      const QString qSuit = QString::fromUtf8(glyphSuits[suit]);
      QFont qFont = qPainter_.font();
      qFont.setPixelSize(sizeFont);
      QFont qFontSuits = QFont("Arial");
      qFontSuits.setWeight(QFont::Normal);
      qFontSuits.setPixelSize(1.5 * sizeFont);
      qPainter.setPen(suit & Cards::Black ? qColorBlack : qColorRed);
      const qreal wTxt = sizeFont, wTxt_2 = wTxt / 2;
      const qreal hTxt = sizeFont, hTxt_2 = hTxt / 2;
      const qreal xTxt = (qSize.width() - wTxt) / 2 - 2;
      const qreal yTxtV = (qSize.height() - 2 * hTxt) / 2;
      const qreal yTxtS = yTxtV - hTxt;
      for (int iX = -1; iX <= 1; iX += 2) {
        for (int iY = -1; iY <= 1; iY += 2) {
          qPainter.setFont(qFont);
          qPainter.drawText(
            QRect(iX * xTxt - wTxt_2, iY * yTxtV - hTxt_2, wTxt, hTxt),
            Qt::AlignCenter | Qt::TextDontClip, qValue);
          qPainter.setFont(qFontSuits);
          qPainter.drawText(
            QRect(iX * xTxt - hTxt_2, iY * yTxtS - hTxt_2, wTxt, hTxt),
            Qt::AlignCenter | Qt::TextDontClip, qSuit);
        }
      }
      // picture in the center
      if (value <= Cards::Num10) {
        struct Point { qreal x, y; };
        static const Point ptsAce[] = {
          { 0, 0 }
        };
        const size_t nPtsAce = std::size(ptsAce);
        static const Point ptsNum2[] = {
          { 0, -h / 3 },
          { 0, +h / 3 }
        };
        const size_t nPtsNum2 = std::size(ptsNum2);
        static const Point ptsNum3[] = {
          { 0, -h / 3 },
          { 0, 0 },
          { 0, +h / 3 }
        };
        const size_t nPtsNum3 = std::size(ptsNum3);
        static const Point ptsNum4[] = {
          { -w / 5, -h / 3 },
          { -w / 5, +h / 3 },
          { +w / 5, -h / 3 },
          { +w / 5, +h / 3 }
        };
        const size_t nPtsNum4 = std::size(ptsNum4);
        static const Point ptsNum5[] = {
          { -w / 5, -h / 3 },
          { -w / 5, +h / 3 },
          { 0, 0 },
          { +w / 5, -h / 3 },
          { +w / 5, +h / 3 }
        };
        const size_t nPtsNum5 = std::size(ptsNum5);
        static const Point ptsNum6[] = {
          { -w / 5, -h / 3 },
          { -w / 5, 0 },
          { -w / 5, +h / 3 },
          { +w / 5, -h / 3 },
          { +w / 5, 0 },
          { +w / 5, +h / 3 }
        };
        const size_t nPtsNum6 = std::size(ptsNum6);
        static const Point ptsNum7[] = {
          { -w / 5, -h / 3 },
          { -w / 5, 0 },
          { -w / 5, +h / 3 },
          { 0, -h / 6 },
          { +w / 5, -h / 3 },
          { +w / 5, 0 },
          { +w / 5, +h / 3 }
        };
        const size_t nPtsNum7 = std::size(ptsNum7);
        static const Point ptsNum8[] = {
          { -w / 5, -h / 3 },
          { -w / 5, +h / 3 },
          { -w / 5, -h / 9 },
          { -w / 5, +h / 9 },
          { +w / 5, -h / 3 },
          { +w / 5, +h / 3 },
          { +w / 5, -h / 9 },
          { +w / 5, +h / 9 }
        };
        const size_t nPtsNum8 = std::size(ptsNum8);
        static const Point ptsNum9[] = {
          { -w / 5, -h / 3 },
          { -w / 5, +h / 3 },
          { -w / 5, -h / 9 },
          { -w / 5, +h / 9 },
          { 0, 0 },
          { +w / 5, -h / 3 },
          { +w / 5, +h / 3 },
          { +w / 5, -h / 9 },
          { +w / 5, +h / 9 }
        };
        const size_t nPtsNum9 = std::size(ptsNum9);
        static const Point ptsNum10[] = {
          { -w / 5, -h / 3 },
          { -w / 5, +h / 3 },
          { -w / 5, -h / 9 },
          { -w / 5, +h / 9 },
          { 0, -h * 2 / 9 },
          { 0, +h * 2 / 9 },
          { +w / 5, -h / 3 },
          { +w / 5, +h / 3 },
          { +w / 5, -h / 9 },
          { +w / 5, +h / 9 }
        };
        const size_t nPtsNum10 = std::size(ptsNum10);
        static const struct Image {
          // scale of symbols
          qreal scale;
          // number of symbols
          size_t n;
          // position of symbols
          const Point *const pts;
        } images[] = {
#define INIT(S, V) { S, nPts##V, pts##V }
          INIT(3.0, Ace),
          INIT(2.0, Num2),
          INIT(2.0, Num3),
          INIT(2.0, Num4),
          INIT(2.0, Num5),
          INIT(2.0, Num6),
          INIT(2.0, Num7),
          INIT(2.0, Num8),
          INIT(2.0, Num9),
          INIT(2.0, Num10)
#undef INIT
        };
        const Image &image = images[value];
        qFontSuits.setPixelSize(sizeFont * image.scale);
        const qreal wTxt = sizeFont * image.scale, wTxt_2 = wTxt / 2;
        const qreal hTxt = sizeFont * image.scale, hTxt_2 = hTxt / 2;
        qPainter.setFont(qFontSuits);
        for (size_t i = 0; i < image.n; ++i) {
          const Point &pt = image.pts[i];
          qPainter.drawText(
            QRect(pt.x - wTxt_2, pt.y - hTxt_2, wTxt, hTxt),
            Qt::AlignCenter, qSuit);
        }
      } else {
        static const char *glyphs[] = {
          "\xe2\x99\x98", // "\xe2\x99\x9a",
          "\xe2\x99\x95", // "\xe2\x99\x9e",
          "\xe2\x99\x94"  // "\xe2\x99\x9b"
        };
        const qreal sizeFont = QCards::sizeFont * 4;
        qFontSuits.setPixelSize(sizeFont);
        const qreal wTxt = sizeFont, wTxt_2 = wTxt / 2;
        const qreal hTxt = sizeFont, hTxt_2 = hTxt / 2;
        qPainter.setFont(qFontSuits);
        qPainter.drawText(
          QRectF(-wTxt_2, -hTxt_2, wTxt, hTxt),
          Qt::AlignCenter, QString::fromUtf8(glyphs[value - Cards::Jack]));
      }
    }
    cache.qPixmapsCards[toIndex(suit, value)] = qPixmap;
  }
  return paint(qPainter, cache.scale, qPos, qPixmap);
}

QRectF paintBack(QPainter& qPainter, Cache& cache, const QPointF& qPos)
{
  if (cache.qPixmapCardsBack.isNull()) {
    QPainter& qPainter_ = qPainter;
    QPixmap qPixmap = cache.makeQPixmap();
    { QPainter qPainter(&qPixmap);
      qPainter.setRenderHint(QPainter::Antialiasing);
      qPainter.setRenderHint(QPainter::TextAntialiasing);
      qPainter.scale(cache.scale, cache.scale);
      const QRectF qRect = paintBg(qPainter, QPointF(0, 0));
      // draw back
      qPainter.translate(qSize.width() / 2, qSize.height() / 2);
      const qreal sizeFont = QCards::sizeFont * 7;
      QFont qFont = qPainter_.font();
      qFont.setPixelSize(sizeFont);
      qPainter.setFont(qFont);
      qPainter.setPen(QColor(0, 0, 192));
      const qreal wTxt = sizeFont, wTxt_2 = wTxt / 2;
      const qreal hTxt = sizeFont, hTxt_2 = hTxt / 2;
      qPainter.setFont(qFont);
      qPainter.drawText(
        QRectF(-wTxt_2, -hTxt_2, wTxt, hTxt),
        Qt::AlignCenter, QString::fromUtf8("\xe2\x9d\x80"));
    }
    cache.qPixmapCardsBack = std::move(qPixmap);
  }
  return paint(qPainter, cache.scale, qPos, cache.qPixmapCardsBack);
}

} // namespace QCards
