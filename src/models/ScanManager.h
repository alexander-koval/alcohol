#ifndef SCANMANAGER_H
#define SCANMANAGER_H

#include <QObject>

class ScanManager : public QObject
{
    Q_OBJECT
public:
    explicit ScanManager(QObject *parent = nullptr);

signals:

public slots:
};

#endif // SCANMANAGER_H