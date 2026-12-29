#ifndef Q_BOARD_KLONDIKE_H
#define Q_BOARD_KLONDIKE_H

// own header:
#include <QBoard.h>
#include "GameKlondike.h"

class QBoardKlondike: public QBoard {

  private:
    GameKlondike game;

  public:
    /** constructor.
     *
     * @param pQParent pointer to parent widget
     */
    explicit QBoardKlondike(QWidget* pQParent = nullptr);

    virtual ~QBoardKlondike() = default;

    QBoardKlondike(const QBoardKlondike&) = delete;
    QBoardKlondike operator=(const QBoardKlondike&) = delete;

};

#endif // Q_BOARD_KLONDIKE_H
