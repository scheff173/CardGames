// Qt header:
#include <QApplication>

// own header:
#include <QGameMainWindowT.h>
#include "QBoardKlondike.h"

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
  QGameMainWindowT<QBoardKlondike> qWinMain(
    "Klondike", "Klondike Solitaire");
  qWinMain.show();
  // install signal handlers
  // runtime loop
  return app.exec();
}
