#ifndef APPCONTEXT_H
#define APPCONTEXT_H

#include <QObject>
#include <QQmlContext>
#include "models/ModelsFwd.h"


class AppContext : public QObject {
Q_OBJECT
using Base = QObject;
public:
    AppContext(QObject* parent = nullptr);

    void addContextProperty(QQmlContext* context);

private:
    DataManagerPtr m_dataManager;
    ScanManagerPtr m_scanManager;
};

#endif // APPCONTEXT_H
