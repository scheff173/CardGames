// own header:
#include <QCards.h>

// header of this module:
#include "QBoardKlondike.h"

// Construction & Destruction

namespace {

const qreal wSpc = QCards::w / 8;
const qreal hSpc = QCards::h / 4;
auto wFit = [&]() { return wSpc + 7 * (QCards::w + wSpc); };

} // namespace

QBoardKlondike::QBoardKlondike(QWidget* pQParent):
  QBoard(game, wFit(), pQParent)
{
  auto getX = [&](int i) { return wSpc + i * (QCards::w + wSpc); };
  const qreal y0 = hSpc;
  const qreal y1 = y0 + QCards::h + hSpc;
  const RefQDeck refQDeckTalon
    = std::make_shared<QDeck>(game.deckTalon, QPointF(getX(0), y0));
  addDeck(refQDeckTalon);
  const RefQDeck refQDeckSrc
    = std::make_shared<QDeck>(game.deckSrc, QPointF(getX(1), y0),
      QPointF(wSpc, 0.0), 3);
  addDeck(refQDeckSrc);
  { int i = 3;
    for (Deck& deck : game.decksDst) {
      addDeck(std::make_shared<QDeck>(deck, QPointF(getX(i++), y0)));
    }
  }
  { int i = 0;
    for (Deck& deck : game.decksAux) {
      addDeck(
        std::make_shared<QDeck>(
          deck, QPointF(getX(i++), y1), QPointF(0.0, hSpc)));
    }
  }
}
