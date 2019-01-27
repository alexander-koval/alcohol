#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QZXing.h>
#include "FrameAnalyzer.h"

int main(int argc, char *argv[])
{
    QZXing::registerQMLTypes();
    qmlRegisterType<FrameAnalyzer>("FrameAnalyzer", 1, 0, "FrameAnalyzer");
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:qml/main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
