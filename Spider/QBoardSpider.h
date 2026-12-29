#ifndef Q_BOARD_SPIDER_H
#define Q_BOARD_SPIDER_H

// own header:
#include <QBoard.h>
#include "GameSpider.h"

class QBoardSpider: public QBoard {

  private:
    GameSpider game;

  public:
    /** constructor.
     *
     * @param pQParent pointer to parent widget
     */
    explicit QBoardSpider(QWidget* pQParent = nullptr);

    virtual ~QBoardSpider() = default;

    QBoardSpider(const QBoardSpider&) = delete;
    QBoardSpider operator=(const QBoardSpider&) = delete;

};

#endif // Q_BOARD_SPIDER_H
