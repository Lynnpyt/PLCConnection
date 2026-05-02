#include "PLCConnection.h"
#include <QtWidgets/QApplication>
#include "KeyenceNanoSerialOverTcp.h"
#include "QTextCodec.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    PLCConnection w;
    w.show();
    return a.exec();
}