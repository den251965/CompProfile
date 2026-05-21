#include "compprofile.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CompProfile w;
    w.show();
    return a.exec();
}
