// own header:
#include <QCards.h>

// header of this module:
#include "QBoardSpider.h"

// Construction & Destruction

namespace {

const qreal wSpc = QCards::w / 8;
const qreal hSpc = QCards::h / 4;
auto wFit = [&]() { return wSpc + 10 * (QCards::w + wSpc); };

} // namespace

QBoardSpider::QBoardSpider(QWidget* pQParent):
  QBoard(game, wFit(), pQParent)
{
  auto getX = [&](int i) { return wSpc + i * (QCards::w + wSpc); };
  const qreal y0 = hSpc;
  const qreal y1 = y0 + QCards::h + hSpc;
  const RefQDeck refQDeckTalon
    = std::make_shared<QDeck>(game.deckTalon, QPointF(getX(0), y0));
  addDeck(refQDeckTalon);
  { int i = 2;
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
