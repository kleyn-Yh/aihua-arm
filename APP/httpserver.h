#ifndef HTTPSERVER_H
#define HTTPSERVER_H

#include <QObject>
#include "httpserver/httprequesthandler.h"
#include <QSettings>
#include "httpserver/httplistener.h"	//新增代码
#include "httpserver/httprequesthandler.h"	//新增代码
#include "httpserver/staticfilecontroller.h"
#include <QFile>
#include <QFileInfo>
#include <QProcess>

#include <QDir>

class HttpServer  : public stefanfrings::HttpRequestHandler
{
    Q_OBJECT
public:
    explicit HttpServer(QObject *parent = nullptr);

    void service(stefanfrings::HttpRequest& request, stefanfrings::HttpResponse& response);

     QMutex mutex;  //互斥锁

     bool httpConnectFlag;
signals:

    void sendfileTosftp(QString filename);

};

#endif // HTTPSERVER_H
