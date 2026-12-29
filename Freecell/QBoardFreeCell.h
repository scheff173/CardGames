#ifndef Q_BOARD_FREE_CELL_H
#define Q_BOARD_FREE_CELL_H

// own header:
#include <QBoard.h>
#include "GameFreeCell.h"

class QBoardFreeCell: public QBoard {

  private:
    GameFreeCell game;

  public:
    /** constructor.
     *
     * @param pQParent pointer to parent widget
     */
    explicit QBoardFreeCell(QWidget* pQParent = nullptr);

    virtual ~QBoardFreeCell() = default;

    QBoardFreeCell(const QBoardFreeCell&) = delete;
    QBoardFreeCell operator=(const QBoardFreeCell&) = delete;

};

#endif // Q_BOARD_FREE_CELL_H
