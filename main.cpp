#include <QApplication>
#include "BlockWindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    BlockWindow w;
    w.show();
    return a.exec();
}
