// Qt header:
#include <QApplication>

// own header:
#include <QGameMainWindowT.h>
#include "QBoardSpider.h"

/** main function.
 *
 * @param argc number of command line arguments
 * @param argv command line arguments
 * @return 0 ... OK\n
 *         else ... error
 */
int main(int argc, char** argv)
{
  QApplication app(argc, argv);
  // setup GUI
  QGameMainWindowT<QBoardSpider> qWinMain(
    "Spider", "Spider Solitaire");
  qWinMain.show();
  // install signal handlers
  // runtime loop
  return app.exec();
}
