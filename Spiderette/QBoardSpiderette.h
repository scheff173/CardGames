#ifndef Q_BOARD_SPIDERETTE_H
#define Q_BOARD_SPIDERETTE_H

// own header:
#include <QBoard.h>
#include "GameSpiderette.h"

class QBoardSpiderette: public QBoard {

  private:
    GameSpiderette game;

  public:
    /** constructor.
     *
     * @param pQParent pointer to parent widget
     */
    explicit QBoardSpiderette(QWidget* pQParent = nullptr);

    virtual ~QBoardSpiderette() = default;

    QBoardSpiderette(const QBoardSpiderette&) = delete;
    QBoardSpiderette operator=(const QBoardSpiderette&) = delete;

};

#endif // Q_BOARD_SPIDERETTE_H
