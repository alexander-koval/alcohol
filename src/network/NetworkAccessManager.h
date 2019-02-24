#ifndef NETWORKACCESSMANAGER_H
#define NETWORKACCESSMANAGER_H

#include <QObject>
#include "INetworkAccessManager.h"

class NetworkAccessManager : public QObject, public INetworkAccessManager
{
    Q_OBJECT
public:
    explicit NetworkAccessManager(QObject *parent = nullptr);

    ~NetworkAccessManager() override;

    QNetworkReply* get(const QNetworkRequest&) override;

    bool isNetworkAccessible() const override;

signals:

public slots:
};

#endif // NETWORKACCESSMANAGER_H
