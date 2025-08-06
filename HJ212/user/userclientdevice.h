#ifndef USERCLIENTDEVICE_H
#define USERCLIENTDEVICE_H

#include <QTimer>
#include <QWidget>
#include "userrunninglog.h"
#include "HJ212/device/userdevice.h"
#include "HJ212/protocol/userprotocol.h"

class UserClientDevice : public UserRunningLog
{
    Q_OBJECT
public:
    UserClientDevice(const QStringList &baseInfo,QWidget *parent = 0);
    virtual ~UserClientDevice();
    virtual QString identifier(); //获取数采仪唯一标识
    virtual UserDevice* device(); //获取数采仪
    virtual void initialization(); //数采仪初始化
    virtual void start(); //数采仪开机
    virtual void stop(); //数采仪关机
    virtual bool state(); //数采仪状态
    virtual void setChildIdentifirtList(const QStringList &list); //设置数采仪链接槽唯一标识
    QString packBag(int cn,bool reply=false,bool split=false,bool updateQN = false);
    void sendPackMsg(const QString & id,const QString & msg,bool reply=false,bool split=false);      //发送打包数据 根据长度判断是否拆包 根据命令号判断是否需要应答
    void sendPackMsg(const QString & msg,bool reply=false,bool split=false);      //发送打包数据 根据长度判断是否拆包 根据命令号判断是否需要应答
    void setVersion(int ver);
public slots:
    void socketLinkerBuildHandle(const QString &id,const QString &ipaddr,int port);
    void socketLinkerCloseHandle(const QString &id);
    void socketRunningLogHandle(const QString &id,const QString &log);
    void socketReceiveMsgHandle(const QString &id,const QString &msg);
    void socketSendMsgHandle(const QString &id,const QString &msg);
signals:
    void sendMsg(const QString &id,const QString &msg);
    void linkerBuild(const QString &id,const QString &ipaddr,int port);
    void linkerClose(const QString &id);
private:
    QString DeviceCode; //数采仪编码
    QStringList ConnectIDList; //数采仪链接槽ID列表
    QList<bool> ConnectStateList; //数采仪链接槽状态列表

    UserDevice *Device; //数采仪设备
    UserProtocol *Protocol; //环保国标协议
    QTimer m_TimerManager;
private slots:
    void deviceRunningLogHandle(const QString &log);
    void devicePackAndSendMsgHandle(QString id,QString *msg,int cn,bool reply,bool split);

    void onTimeOut();
};

#endif // USERCLIENTDEVICE_H
