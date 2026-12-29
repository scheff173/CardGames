
#include <QApplication>

#include "../QBoard.h"
#include "../QCards.h"
#include "../QDeck.h"

int main(int argc, char** argv)
{
  QApplication app(argc, argv);
  // setup data
  auto always = [](Deck::iterator, Deck::iterator) { return true; };
  Deck deck1(always, always), deck2(always, always), deck3(always, always);
  deck1.fill();
  deck2.fill();
  for (Card& card : deck2) card.open = true;
  // setup GUI
  const qreal spc = QCards::w / 8.0;
  QBoard qBoard(spc + 7 * (QCards::w + spc));
  qBoard.setWindowTitle("Test QBoard::paint()");
  qBoard.resize(800, 600);
  const QPointF qOffs(QCards::sizeFont + 2, 0);
  qreal y = spc;
  QDeck qDeck1(deck1, QPointF(spc, y), qOffs);
  y += QCards::h + spc;
  QDeck qDeck2(deck2, QPointF(spc, y), qOffs);
  y += QCards::h + spc;
  QDeck qDeck3(deck3, QPointF(spc, y));
  qBoard.addDeck(qDeck1);
  qBoard.addDeck(qDeck2);
  qBoard.addDeck(qDeck3);
  qBoard.show();
  // runtime loop
  return app.exec();
}
