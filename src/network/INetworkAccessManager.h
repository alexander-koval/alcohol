#ifndef INETWORKACCESSMANAGER_H
#define INETWORKACCESSMANAGER_H

#include <QNetworkReply>
#include <QNetworkRequest>

class INetworkAccessManager {
public:
    virtual ~INetworkAccessManager() = 0;

    virtual QNetworkReply* get(const QNetworkRequest& request) = 0;

    virtual bool isNetworkAccessible() const = 0;
};

#endif // INETWORKACCESSMANAGER_H
