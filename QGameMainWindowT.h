#ifndef Q_GAME_MAIN_WINDOW_T_H
#define Q_GAME_MAIN_WINDOW_T_H

// Qt header:
#include <QAction>
#include <QLabel>
#include <QMainWindow>
#include <QMenuBar>
#include <QSettings>
#include <QToolBar>

// own header:
#include "QBoard.h"
#include "QUSpinBox.h"

struct QInitResources {
  QInitResources()
  {
    Q_INIT_RESOURCE(CardGames);
  }
};

template <class Board>
class QGameMainWindowT: private QInitResources, public QMainWindow {

  public:
    static inline const char* const IniDBSeed = "game/seed";

  private:
    QSettings _qIniDB;
    QMenuBar _qMenuBar;
    QMenu _qMenuGame;
    QMenu _qMenuEdit;
    QAction _qCmdGame;
    QAction _qCmdStart;
    QAction _qCmdReset;
    QAction _qCmdEdit;
    QAction _qCmdUndo;
    QAction _qCmdRedo;
    QToolBar _qToolBar;
    QUSpinBox _qEditSeed;
    Board _qBoard;
    uint _seed = 0;

  public:
    /** constructor.
     *
     * @param app the application name (for ini DB)
     * @param title the application title
     */
    QGameMainWindowT(const char* name, const char* title);

    void start();

    void updateActiveCmds();
};

template <class Board>
QGameMainWindowT<Board>::QGameMainWindowT(
  const char* name, const char* title):
  QInitResources(), QMainWindow(),
  _qIniDB("CardGames", name),
  _qCmdStart("Start"),
  _qCmdReset("Reset"),
  _qCmdUndo(QIcon(":/icons/edit-undo.svg"), "Undo"),
  _qCmdRedo(QIcon(":/icons/edit-redo.svg"), "Redo"),
  _qCmdGame("Game"),
  _qCmdEdit("Edit"),
  _seed(_qIniDB.value(IniDBSeed).toUInt())
{
  _qCmdStart.setShortcut(Qt::Key_F2);
  _qCmdStart.setShortcutContext(Qt::ApplicationShortcut);
  _qCmdUndo.setShortcut(QKeySequence::Undo);
  _qCmdUndo.setShortcutContext(Qt::ApplicationShortcut);
  _qCmdRedo.setShortcut(QKeySequence::Redo);
  _qCmdRedo.setShortcutContext(Qt::ApplicationShortcut);
  _qMenuGame.addAction(&_qCmdStart);
  _qMenuGame.addAction(&_qCmdReset);
  _qCmdGame.setMenu(&_qMenuGame);
  _qMenuBar.addAction(&_qCmdGame);
  _qMenuEdit.addAction(&_qCmdUndo);
  _qMenuEdit.addAction(&_qCmdRedo);
  _qCmdEdit.setMenu(&_qMenuEdit);
  _qMenuBar.addAction(&_qCmdEdit);
  this->setMenuBar(&_qMenuBar);
  _qToolBar.addAction(&_qCmdStart);
  _qToolBar.addAction(&_qCmdReset);
  _qToolBar.addSeparator();
  _qToolBar.addAction(&_qCmdUndo);
  _qToolBar.addAction(&_qCmdRedo);
  _qToolBar.addSeparator();
  _qToolBar.addWidget(new QLabel("Game:"));
  _qEditSeed.setValue(_seed);
  _qToolBar.addWidget(&_qEditSeed);
  this->addToolBar(&_qToolBar);
  this->setCentralWidget(&_qBoard);
  updateActiveCmds();
  // install signal handlers
  QObject::connect(&_qCmdStart, &QAction::triggered,
    this, &QGameMainWindowT::start);
  QObject::connect(&_qCmdReset, &QAction::triggered,
    &_qBoard, &QBoard::reset);
  QObject::connect(&_qCmdUndo, &QAction::triggered,
    &_qBoard, &QBoard::undo);
  QObject::connect(&_qCmdRedo, &QAction::triggered,
    &_qBoard, &QBoard::redo);
  QObject::connect(&_qEditSeed, &QUSpinBox::valueChanged,
    [this](uint value) { _seed = value; });
  QObject::connect(&_qBoard, &QBoard::cmdStateChanged,
    this, &QGameMainWindowT::updateActiveCmds);
  // start game
  start();
}

template <class Board>
void QGameMainWindowT<Board>::updateActiveCmds()
{
  const QBoard::CmdState cmdState = _qBoard.getCmdState();
  _qCmdUndo.setEnabled(cmdState.undo);
  _qCmdRedo.setEnabled(cmdState.redo);
}

template <class Board>
void QGameMainWindowT<Board>::start()
{
  _qBoard.start(_seed);
  _qEditSeed.setValue(_seed);
  _qIniDB.setValue(IniDBSeed, _seed);
  ++_seed;
}

#endif // Q_GAME_MAIN_WINDOW_T_H
