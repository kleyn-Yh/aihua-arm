#ifndef USERSERVERDEVICELINKSERIAL_H
#define USERSERVERDEVICELINKSERIAL_H

#include <QMutex>
#include <QWidget>
#include <qextserialport/qextserialport.h>
#include "userrunninglog.h"
#include "HJ212/network/usertcpsocket.h"
#include "HJ212/protocol/userprotocol.h"
#include "HJ212/device/userdevice.h"

class UserServerDeviceLinkSerial : public UserRunningLog
{
    Q_OBJECT
public:
    UserServerDeviceLinkSerial(QStringList baseInfo,QStringList vSerialInfo,QWidget *parent = 0);
    virtual ~UserServerDeviceLinkSerial();
    virtual QString identifier(); //获取监测点唯一标识
    virtual UserDevice* device(); //获取监测点数采仪
    virtual void initialization(); //监测点数采仪初始化
    virtual void start(); //监测点链接
    virtual void stop(); //监测点断开
    virtual bool state(); //监测点状态
    virtual void sendMessage(const QString &msg); //发送消息

    void setProtocolVersion(int version);   //设置解析版本 2005/2017
    QString packBag(int cn,bool reply=false,bool split=false,bool updateQN = false);
    void sendPackMsg(const QString & id,const QString & msg,bool reply=false,bool split=false);      //发送打包数据 根据长度判断是否拆包 根据命令号判断是否需要应答
    void setVersion(int ver);//设置通讯版本
    QString judgetDataIsOk(const QString &buffer);
    QString toAddress();
public slots:
    void sendMsgHandle(const QString &msg);
    void devicePackAndSendMsgHandle(QString id, QString *msg, int cn, bool reply, bool split);
signals:

private:
    QString DeviceCode;

    UserDevice *Device; //监测点数采仪
    UserProtocol *Protocol; //环保国标协议
    QMutex DataMutex;
    bool normalConnection = false;          //通讯超时或未连接则表示连接异常 = false   接受到数据或连接设备时 = true

private slots:
    void deviceRunningLogHandle(const QString &log);
    void deviceSendMsgHandle(const QString &msg);
    void onTimerOut();

private:
    QMutex             m_DataRecLock;                    //串口数据接收锁
    QString            m_DataRecData;                    //接收到的数据
    bool               m_bSerialComAlive;                //串口是否打开
    QextSerialPort*    m_SerialCom = nullptr;            //串口通信对象
    QTimer             *TimeClock = nullptr;
    QMap<QString,NetData> m_vSerialData;                 //QN  +  NetData

    QString            m_SerialPortName;                 //串口端口号
    int                m_baud;
    int                m_dataBit;
    int                m_Parity;
    int                m_stopBit;
private slots:
    void CloseSerial();
    void readSerialData();                               //读取串口数据
    void openSerialPort();
};

#endif // USERSERVERDEVICELINKSERIAL_H
