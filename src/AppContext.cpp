#include "AppContext.h"
#include <QZXing.h>
#include "statusbar.h"
#include "FrameAnalyzer.h"
#include "BarcodeDecodeFilter.h"
#include "models/DataManager.h"
#include "models/ScanManager.h"

AppContext::AppContext(QObject *parent)
    : Base(parent)
    , m_dataManager(std::make_shared<DataManager>())
    , m_scanManager(std::make_shared<ScanManager>())
{
    QZXing::registerQMLTypes();
    qmlRegisterType<FrameAnalyzer>("FrameAnalyzer", 1, 0, "FrameAnalyzer");
    qmlRegisterType<BarcodeDecodeFilter>("BarcodeDecodeFilter", 1, 0, "BarcodeDecodeFilter");
    qmlRegisterType<StatusBar>("StatusBar", 0, 1, "StatusBar");
}

void AppContext::addContextProperty(QQmlContext *context) {
    context->setContextProperty("dataManager", m_dataManager.get());
    context->setContextProperty("scanManager", m_scanManager.get());
}
