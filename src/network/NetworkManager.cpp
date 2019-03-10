#include "NetworkManager.h"
#include "NetworkAccessManager.h"
#include "NetworkRequest.h"
#include "AppContext.h"
#include <QUrl>

NetworkManager::NetworkManager(QObject *parent) : QObject(parent)
{

}

void NetworkManager::request(const QUrl &url) {
    AppContext& ctx = context();
//    NetworkRequestPtr request = std::make_shared<NetworkRequest>();
}
