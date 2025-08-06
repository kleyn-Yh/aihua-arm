#ifndef USERSERVERHANDLESERIAL_H
#define USERSERVERHANDLESERIAL_H

#include <QGridLayout>
#include <QWidget>

#include "userrunninglog.h"
#include "userserverlisten.h"
#include "userserverdevicelinkSerial.h"
#include "HJ212/protocol/userprotocol.h"

class UserServerHandleSerial : public QWidget
{
    Q_OBJECT
public:
    explicit UserServerHandleSerial(QStringList baseInfo,QStringList vSerialInfo,QString version,QWidget *parent = 0);
    ~UserServerHandleSerial();

    QString packBag(int cn,bool reply=false,bool split=false,bool updateQN = false);                //组包
    bool sendBag(QString BagData);          //发送数据包

    void startServer(const QStringList &mnList);
    void stopServer();
    void deleteServer();


    void setVersion(int ver);
signals:

private:
    QGridLayout *mainLayout;
    UserServerDeviceLinkSerial* m_server;    //服务器对应MN检测点管理UserServerDeviceLink  统一管理

    int currentServerIndex = 0;
    int HJVersion = 1;              //0-2005 1-2017
private slots:

};

#endif // USERSERVERHANDLESERIAL_H
