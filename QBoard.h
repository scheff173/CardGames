#ifndef Q_BOARD_H
#define Q_BOARD_H

// standard C++ header:
#include <memory>
#include <vector>

// Qt header:
#include <QAbstractScrollArea>
#include <QElapsedTimer>
#include <QTimer>

// own header:
#include "Game.h"
#include "QDeck.h"

class QBoard: public QAbstractScrollArea {

  Q_OBJECT

  public:
    using CmdState = Game::CmdState;

  private:
    /// game
    Game& _game;
    /// seed of last started game
    uint _seed;
    /// width of decks to fit into width of viewport
    qreal _wFit;
    /// pointers to decks
    std::vector<RefQDeck> _refQDecks;
    /// scale factor to fit #_wFit into width of viewport
    qreal _scale;
    /// bundled data for mouse interaction with left button down
    struct BtnLeft {
      /// local mouse coordinates at button press
      QPointF qPosMouse;
      /// mouse coordinates in board at button press
      QPointF qPos;
      /// pointer to affected deck
      PtrQDeck ptrQDeck;
      /// touched sub-element in affected deck
      QDeck::Element what;
      /// index of touched card (if `what == QDeck::Element::Card`)
      size_t iCard;
      /** position of touched card in board
       * (if `what == QDeck::Element::Card`)
       */
      QPointF qPosCard;
      /// interaction mode
      enum class Mode {
        None,
        Drag,
        Ignore
      } mode;
    } _btnLeft;
    /// deck for dragged cards
    Deck _deckDrag;
    /// deck renderer for dragged cards
    QDeck _qDeckDrag;
    /// Qt timer for scrolling
    QTimer _qTimerScroll;
    /// cache for card painting
    QCards::Cache _cacheCards;
    /// done animation
    struct {
      QTimer qTimer;
      QElapsedTimer qTime;
      int dtAnim = 1000;
      qreal progress = 0.0;
      QFont qFont;
      const QString qText = "Won!";
    } _animDone;

  signals:
    void cmdStateChanged(Game::CmdState);

  public:
    /** constructor.
     *
     * @param game the game to wrap
     * @param wFit width to fit into board
     * @param pQParent 
     */
    explicit QBoard(Game& game, qreal wFit, QWidget* pQParent = nullptr);

    virtual ~QBoard() = default;

    QBoard(const QBoard&) = delete;
    QBoard operator=(const QBoard&) = delete;

  public:
    /// @name Specific Access: Setup
    ///@{

    size_t addDeck(const RefQDeck& refQDeck);

    size_t addDeck(QDeck& qDeck)
    {
      return addDeck(RefQDeck(&qDeck, [](QDeck*) { }));
    }

    ///@}
  public:
    /// @name Specific Access: Miscellaneous
    ///@{

    QPointF getScrollOffs() const;

    void update() { viewport()->update(); }

    std::pair<RefQDeck, QDeck::Hit> find(const QPointF& qPos) const;

    CmdState getCmdState() const { return _game.getCmdState(); }

    ///@}
  public:
    /// @name User Commands
    ///@{

    void start(uint seed);

    void reset();

    void undo();

    void redo();

    ///@}
  protected:
    /// @name Overloaded Event Handlers
    ///@{

    virtual void resizeEvent(QResizeEvent* pQEvent) override;

    virtual void paintEvent(QPaintEvent* pQEvent) override;

    virtual void mousePressEvent(QMouseEvent* pQEvent) override;

    virtual void mouseMoveEvent(QMouseEvent* pQEvent) override;

    virtual void mouseReleaseEvent(QMouseEvent* pQEvent) override;

    virtual void mouseDoubleClickEvent(QMouseEvent* pQEvent) override;

    ///@}
  private:
    /// @name Internal Stuff
    ///@{

    void startDoneAnim();

    ///@}
  private:
    /// @name Internal Stuff: Signal Handlers
    ///@{

    void onQTimerScrollSigTimeout();

    void onQTimerDoneAnimSigTimeOut();

    ///@}
};

#endif // Q_BOARD_H
