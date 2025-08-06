#ifndef USERCLIENTSOCKETLINK_H
#define USERCLIENTSOCKETLINK_H

#include <QMutex>
#include <QWidget>
#include "userrunninglog.h"
#include "HJ212/network/usertcpclient.h"
#include "HJ212/device/userdevice.h"

class UserClientSocketLink : public UserRunningLog
{
    Q_OBJECT
public:
    UserClientSocketLink(const QString &mn,const QString &ipaddr,int port,QWidget *parent=0);
    virtual ~UserClientSocketLink();
    virtual QString identifier();
    virtual UserDevice* device();
    virtual void start();
    virtual void stop();
    virtual bool state();
    virtual void sendMessage(const QString &msg);
    void setDevice(UserDevice *device) {Device = device;}
public slots:
    void sendMsgHandle(const QString &id,const QString &msg);
signals:
    void runningLog(const QString &id,const QString &log);
    void receiveMsg(const QString &id,const QString &msg);
    void sendMsg(const QString &id,const QString &msg);
    void linkerBuild(const QString &id,const QString &ipaddr,int port);
    void linkerClose(const QString &id);
private:
    QString ServerIPAddr;
    int ServerPort;
    QString DeviceCode;             //MN
    QStringList DeviceConfig;
    UserTcpClient *tcpClient;

    UserDevice *Device;
    QString toAddress();
    QMap<QString,NetData> m_vNetData;   //QN  +  NetData
    QTimer TimeClock;
    QMutex DataMutex;
    bool normalConnection = false;          //通讯超时或未连接则表示连接异常 = false   接受到数据或连接设备时 = true
private slots:
    void tcpClientRunningLogHandle(const QString &log);
    void tcpClientLinkerBuildHandle(const QString &ipaddr,int port);
    void tcpClientLinkerCloseHandle();
    void tcpClientReceiveMsgHandle(const QString &msg);
    void onTimerOut();
};

#endif // USERCLIENTSOCKETLINK_H
