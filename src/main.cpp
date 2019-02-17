#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QZXing.h>
#include "FrameAnalyzer.h"
#include "BarcodeDecodeFilter.h"
#include "statusbar.h"

int main(int argc, char *argv[])
{
    QZXing::registerQMLTypes();
    qmlRegisterType<FrameAnalyzer>("FrameAnalyzer", 1, 0, "FrameAnalyzer");
    qmlRegisterType<BarcodeDecodeFilter>("BarcodeDecodeFilter", 1, 0, "BarcodeDecodeFilter");
    qmlRegisterType<StatusBar>("StatusBar", 0, 1, "StatusBar");

    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:qml/main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
