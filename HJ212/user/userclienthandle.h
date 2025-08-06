#ifndef USERCLIENTHANDLE_H
#define USERCLIENTHANDLE_H

#include <QGridLayout>
#include <QWidget>
#include "userrunninglog.h"
#include "userclientdevice.h"
#include "userclientsocketlink.h"
#include "HJ212/protocol/userprotocol.h"

class UserClientHandle : public QWidget
{
    Q_OBJECT
public:
    //TCP
    explicit UserClientHandle(QStringList baseInfo,QList<QPair<QString,int>> vSocketInfo,QWidget *parent=0);
    //串口
    explicit UserClientHandle(QStringList baseInfo,QStringList vSerialInfo,QWidget *parent=0);

    ~UserClientHandle();
    void startClient();
    void stopClient();
    void startDevice(const QString &mn, const QList<QStringList> &serList);
    UserClientDevice* Device() {return device;}
    QString packBag(int cn,bool reply=false,bool split=false,bool updateQN = false);
    void sendPackMsg(const QString & id,const QString & msg,bool reply=false,bool split=false);      //发送打包数据 根据长度判断是否拆包 根据命令号判断是否需要应答
    void sendPackMsg(const QString & msg,bool reply=false,bool split=false);      //发送打包数据 根据长度判断是否拆包 根据命令号判断是否需要应答
    void setVersion(int ver);
signals:

private:
    QGridLayout *mainLayout;
    UserClientDevice *device;
    QVector<UserClientSocketLink*> m_vSocket;
    //QVector<UserSerialPort*>       m_vSerialCOM;
private slots:
};

#endif // USERCLIENTHANDLE_H
