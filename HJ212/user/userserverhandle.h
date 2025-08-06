#ifndef USERSERVERHANDLE_H
#define USERSERVERHANDLE_H

#include <QGridLayout>
#include <QWidget>

#include "userrunninglog.h"
#include "userserverlisten.h"
#include "userserverdevicelink.h"
#include "HJ212/protocol/userprotocol.h"

class UserServerHandle : public QWidget
{
    Q_OBJECT
public:
    explicit UserServerHandle(QString ip,int port,QString version,QWidget *parent = 0);
    ~UserServerHandle();

    QString packBag(int cn,bool reply=false,bool split=false,bool updateQN = false);                //组包
    bool sendBag(QString BagData);          //发送数据包

    void createServer(const QString &ipaddr,int port);
    void startServer(const QStringList &mnList);
    void stopServer();
    void deleteServer();

    int findDevice(const QString &ipaddr,int port,const QString &mn);
    void createDevice(const QString &ipaddr,int port,const QStringList &baseInfo);
    void connectDevice(const QString &ipaddr,int port,const QString &mn,UserTcpSocket *socket);
    void disconnectDevice(const QString &ipaddr,int port,const QString &mn);
    void deleteDevice(const QString &ipaddr,int port,const QString &mn);

    void createServerAllDevice(const QString &ipaddr,int port,const QList<QStringList> &baseInfoList);
    void deleteServerAllDevice(const QString &ipaddr,int port);

    void setVersion(int ver);
signals:
    void linkerBuild(const QString &id,const QString &ipaddr,int port);
    void linkerClose(const QString &id);
private:
    QGridLayout *mainLayout;
    UserServerListen *m_server = nullptr;      //服务器状态管理UserServerListen
    QList<UserServerDeviceLink*> m_vDevice;    //服务器对应MN检测点管理UserServerDeviceLink  统一管理

    int currentServerIndex = 0;
    int HJVersion = 1;              //0-2005 1-2017
private slots:
    void listenConnectedHandle(const QString &id,UserTcpSocket *socket); //识别到一个服务器监测设备链接建立槽函数


};

#endif // USERSERVERHANDLE_H
