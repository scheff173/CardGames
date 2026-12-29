// Qt header:
#include <QApplication>
//#include <QDebug>
#include <QMouseEvent>
#include <QPainter>
#include <QScrollBar>

#include "RangeT.h"

// header of this module:
#include "QBoard.h"

// Construction & Destruction

QBoard::QBoard(Game& game, qreal wFit, QWidget* pQParent):
  QAbstractScrollArea(pQParent),
  _game(game),
  _wFit(wFit), _scale(1.0),
  _qDeckDrag(_deckDrag, QPointF())
{
  _qTimerScroll.setInterval(100);
  QObject::connect(&_qTimerScroll, &QTimer::timeout,
    [this]() { onQTimerScrollSigTimeout(); });
  _animDone.qTimer.setInterval(50);
  QObject::connect(&_animDone.qTimer, &QTimer::timeout,
    [this]() { onQTimerDoneAnimSigTimeOut(); });
  _animDone.qFont = font();
}

// Specific Access: Setup

size_t QBoard::addDeck(const RefQDeck& refQDeck)
{
  const size_t i = _refQDecks.size();
  _refQDecks.push_back(refQDeck);
  return i;
}

// Specific Access: Miscellaneous

QPointF QBoard::getScrollOffs() const
{
  return QPointF(
    horizontalScrollBar()->value(), verticalScrollBar()->value());
}

std::pair<RefQDeck, QDeck::Hit> QBoard::find(const QPointF& qPos) const
{
  const QPointF qPosScale = (qPos + getScrollOffs()) / _scale;
  for (const RefQDeck& refQDeck :
    RangeT(_refQDecks.rbegin(), _refQDecks.rend())) {
    const QDeck::Hit hit = refQDeck->find(qPosScale);
    if (hit.what != QDeck::Element::None) return { refQDeck, hit };
  }
  return { RefQDeck(), QDeck::Hit() };
}

// User Commands

void QBoard::start(uint seed)
{
  _seed = seed;
  reset();
}

void QBoard::reset()
{
  _animDone.qTimer.stop();
  _animDone.progress = 0.0;
  const CmdState cmdState = _game.start(_seed);
  update();
  emit cmdStateChanged(cmdState);
}

void QBoard::undo()
{
  const CmdState cmdState = _game.undo();
  update();
  emit cmdStateChanged(cmdState);
}

void QBoard::redo()
{
  const CmdState cmdState = _game.redo();
  update();
  emit cmdStateChanged(cmdState);
}

// Overloaded Event Handlers

void QBoard::resizeEvent(QResizeEvent* pQEvent)
{
  const int wView = viewport()->width(), hView = viewport()->height();
  // determine scaling of cards to fit the board into view
#if 0 // OLD:
  _scale = wView / _wFit;
  /* This has an annoying effect:
   * If a vertical scrollbar is added this reduces the size of the viewport.
   * Hence, the scale will change which in turn could disable the
   * vertical scrollbar.
   * The result is a view with flickering scrollbar.
   */
#else // NEW:
  _scale = width() / _wFit;
#endif // 0
  if (_scale != _cacheCards.scale) _cacheCards.reset(_scale);
  // adjust scrollbar
  horizontalScrollBar()->setPageStep(wView);
  verticalScrollBar()->setPageStep(hView);
  // guess a reasonable scaling of the "Won!" text
  const int size = 10;
  _animDone.qFont.setPixelSize(size);
  QFontMetrics qFontMetrics(_animDone.qFont);
  const QSizeF qSize = qFontMetrics.boundingRect(_animDone.qText).size();
  const double scale
    = std::min(wView / qSize.width(), hView / qSize.height());
  _animDone.qFont.setPixelSize(0.7 * size * scale);
}

void QBoard::paintEvent(QPaintEvent* pQEvent)
{
  QPainter qPainter(viewport());
  const int wView = viewport()->width(), hView = viewport()->height();
  // draw background
  const QColor qColor = QColor::fromRgb(16, 128, 0);
  qPainter.fillRect(0, 0, wView, hView, qColor);
  // draw decks
  const QTransform qMat = qPainter.transform();
#ifdef _WIN32
  QFont qFont("Arial Narrow", 10, QFont::Bold);
#else // (not) _WIN32
  QFont qFont("Times", 10, QFont::Bold);
#endif // _WIN32
  qPainter.translate(
    -horizontalScrollBar()->value(), -verticalScrollBar()->value());
  qPainter.scale(_scale, _scale);
  qPainter.setPen([&]{
    QPen qPen = qPainter.pen();
    qPen.setWidth(0);
    return qPen;
  }());
  const QColor qColorDeck = qColor.lighter();
  QRectF qRect;
  for (const RefQDeck& refQDeck : _refQDecks) {
    qRect
      = qRect.united(refQDeck->paint(qPainter, _cacheCards, qColorDeck));
  }
  // draw dragged cards
  if (_btnLeft.mode == BtnLeft::Mode::Drag) {
    const QPointF qPos
      = viewport()->mapFromGlobal(QCursor::pos()) + getScrollOffs();
    const RefQDeck refQDeck = _btnLeft.ptrQDeck.lock();
    const QPointF d = qPos - _btnLeft.qPos;
    const QPointF dScale = d / _scale;
    _qDeckDrag.setPos(_btnLeft.qPosCard + dScale);
    _qDeckDrag.paint(qPainter, _cacheCards, QColor(0, 0, 0, 0));
  }
  // draw done animation
  if (_animDone.progress > 0.0) {
    qPainter.setTransform(qMat);
    const qreal xC = 0.5 * wView, yC = 0.5 * hView;
    qPainter.translate(xC, yC);
    qPainter.scale(_animDone.progress, _animDone.progress);
    qPainter.setFont(_animDone.qFont);
    qPainter.setPen(Qt::red);
    qPainter.drawText(QRect(-xC, -yC, wView, hView), Qt::AlignCenter,
      _animDone.qText);
  }
  // update scroll bars
  const int w = (int)(_scale * (qRect.x() + qRect.width()));
  const int h = (int)(_scale * (qRect.y() + qRect.height()));
  horizontalScrollBar()->setRange(0, w - viewport()->width());
  verticalScrollBar()->setRange(0, h - viewport()->height());
}

void QBoard::mousePressEvent(QMouseEvent* pQEvent)
{
  if (_game.isDone()) return;
  switch (pQEvent->button()) {
    case Qt::LeftButton: {
      _btnLeft.mode = BtnLeft::Mode::None;
      _btnLeft.qPosMouse = pQEvent->localPos();
      _btnLeft.qPos = _btnLeft.qPosMouse + getScrollOffs();
      std::pair<RefQDeck, QDeck::Hit> hit = find(_btnLeft.qPosMouse);
      const RefQDeck refQDeck = hit.first;
      _btnLeft.ptrQDeck = refQDeck;
      if (refQDeck) {
        _btnLeft.what = hit.second.what;
        _btnLeft.iCard = hit.second.i;
        _btnLeft.qPosCard = refQDeck->getPos() + hit.second.qPosCard;
      }
    } break;
  }
}

void QBoard::mouseMoveEvent(QMouseEvent* pQEvent)
{
  if (_game.isDone()) return;
  if (pQEvent->buttons().testFlag(Qt::LeftButton)) {
    const QPointF qPosMouse = pQEvent->localPos();
    if (qPosMouse.x() < 0 || qPosMouse.x() >= viewport()->width()
      || qPosMouse.y() < 0 || qPosMouse.y() >= viewport()->height()) {
      if (!_qTimerScroll.isActive()) _qTimerScroll.start();
    } else _qTimerScroll.stop();
    const QPointF qPos = pQEvent->localPos() + getScrollOffs();
    switch (_btnLeft.mode) {
      case BtnLeft::Mode::None: {
        const RefQDeck refQDeck = _btnLeft.ptrQDeck.lock();
        if (!refQDeck) break;
        if (_btnLeft.what != QDeck::Element::Card) break;
        if ((_btnLeft.qPos - qPos).manhattanLength()
          >= QApplication::startDragDistance()) {
          // start drag
          Deck& deck = *refQDeck->get();
          const Deck::iterator first = deck.begin() + _btnLeft.iCard;
          const Deck::iterator last = deck.end();
          if (!deck.canPop(deck.size() - _btnLeft.iCard)) {
            _btnLeft.mode = BtnLeft::Mode::Ignore;
            break;
          }
          deck.moveTo(first, last, _deckDrag);
          _qDeckDrag.setOffs(refQDeck->getOffs());
          _qDeckDrag.setPos(_btnLeft.qPosCard);
          _btnLeft.mode = BtnLeft::Mode::Drag;
        } else break;
      } // fall through
      case BtnLeft::Mode::Drag:
        /// @todo check for valid drop deck
        update();
        break;
    }
  }
}

void QBoard::mouseReleaseEvent(QMouseEvent* pQEvent)
{
  if (_game.isDone()) return;
  switch (pQEvent->button()) {
    case Qt::LeftButton: {
      switch (_btnLeft.mode) {
        case BtnLeft::Mode::None: {
          const RefQDeck refQDeck = _btnLeft.ptrQDeck.lock();
          if (!refQDeck) break;
          std::pair<RefQDeck, QDeck::Hit> hit = find(pQEvent->localPos());
          if (hit.first != refQDeck) break;
          if ((_btnLeft.what == QDeck::Element::Card
            || _btnLeft.what == QDeck::Element::Deck)
            && (hit.second.what == QDeck::Element::Card
            || hit.second.what == QDeck::Element::Deck)
            && _game.canDeal(*refQDeck->get())) {
            _game.makeCmd();
            _game.deal();
            update();
          }
        } break;
        case BtnLeft::Mode::Drag: {
          const size_t n = _deckDrag.size();
          std::pair<RefQDeck, QDeck::Hit> hit = find(pQEvent->localPos());
          if (n) {
            const RefQDeck refQDeckFrom = _btnLeft.ptrQDeck.lock();
            _deckDrag.moveTo(*refQDeckFrom->get());
            if (hit.first) {
              const RefDeck& refDeckFrom = refQDeckFrom->get();
              const RefDeck& refDeckTo = hit.first->get();
              // check whether destination deck accepts moved cards
              if (refDeckTo->canPush(*refDeckFrom, n)) {
                _game.makeCmd();
                const Game::CmdState cmdState
                  = _game.move(refDeckFrom, refDeckTo, n);
                emit cmdStateChanged(cmdState);
                if (cmdState.done) startDoneAnim();
              }
            }
          }
          update();
        } break;
      }
      _btnLeft.mode = BtnLeft::Mode::None;
    } break;
  }
}

void QBoard::mouseDoubleClickEvent(QMouseEvent* pQEvent)
{
  if (_game.isDone()) return;
  switch (pQEvent->button()) {
    case Qt::LeftButton: {
      std::pair<RefQDeck, QDeck::Hit> hit = find(pQEvent->localPos());
      const RefQDeck& refQDeck = hit.first;
      if (refQDeck) {
        const RefDeck& refDeck = refQDeck->get();
        if (refDeck && _game.canAutoMove(*refDeck)) {
          _game.makeCmd();
          const Game::CmdState cmdState = _game.autoMove(refDeck);
          update();
          emit cmdStateChanged(cmdState);
          if (cmdState.done) startDoneAnim();
        }
      }
      _btnLeft.ptrQDeck.reset();
      break;
    }
  }
}

// Internal Stuff

void QBoard::startDoneAnim()
{
  if (_animDone.qTimer.isActive()) return;
  _animDone.qTime.start();
  _animDone.qTimer.start();
  _animDone.progress = 0.0;
}

// Internal Stuff: Signal Handlers

void QBoard::onQTimerScrollSigTimeout()
{
  auto dist = [](int x, int xView, int wView) {
    return x < xView ? x - xView
      : x > xView + wView ? x - (xView + wView)
      : 0;
  };
  const QPoint qPos = mapFromGlobal(QCursor::pos());
  horizontalScrollBar()->setValue(
    horizontalScrollBar()->value()
    + dist(qPos.x(), viewport()->x(), viewport()->width()));
  verticalScrollBar()->setValue(
    verticalScrollBar()->value()
    + dist(qPos.y(), viewport()->y(), viewport()->height()));
}

void QBoard::onQTimerDoneAnimSigTimeOut()
{
  const int dt = _animDone.qTime.elapsed();
  if (dt > _animDone.dtAnim) {
    _animDone.progress = 1.0;
    _animDone.qTimer.stop();
  } else _animDone.progress = (qreal)dt / _animDone.dtAnim;
  update();
}