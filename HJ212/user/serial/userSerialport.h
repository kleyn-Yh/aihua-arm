#ifndef USERSERIALPORT_H
#define USERSERIALPORT_H

#include "userrunninglog.h"

#include <QMutex>
#include <QObject>
#include <QTimer>
#include <QThread>

#include <qextserialport/qextserialport.h>

#include <HJ212/device/userdevice.h>

#include <HJ212/network/usertcpsocket.h>

class UserSerialPort : public UserRunningLog
{
    Q_OBJECT
public:
    explicit UserSerialPort(const QString &mn,const QString &portName,int baud,int dataBit,int Parity,int stopBit,QWidget *parent = 0);
    ~UserSerialPort();

    virtual QString identifier();
    virtual UserDevice* device();
    virtual void start();
    virtual void stop();
    virtual bool state();
    virtual void sendMessage(const QString &msg);
    void setDevice(UserDevice *device) {Device = device;}
    void sendSerialData(QString sendData);               //发送串口数据
    QString judgetDataIsOk(const QString &buffer);                               //判断数据是否接受完毕
    QString toAddress();
signals:
    void runningLog(const QString &id,const QString &log);
    void receiveMsg(const QString &id,const QString &msg);
    void sendMsg(const QString &id,const QString &msg);

public slots:
    void sendMsgHandle(const QString &id,const QString &msg);

private slots:
    void initSerialThread();
    void CloseSerialThread();
    void readSerialData();                               //读取串口数据
    void openSerialPort();                               //开启串口

    void onTimerOut();
private:
    QThread*	       m_SerialPortThread = nullptr;

    QMutex             m_DataRecLock;                    //串口数据接收锁
    QString            m_DataRecData;                    //接收到的数据
    bool               m_bSerialComAlive;                //串口是否打开
    QextSerialPort*    m_SerialCom = nullptr;            //串口通信对象

    QString            m_SerialPortName;                 //串口端口号
    int                m_baud;
    int                m_dataBit;
    int                m_Parity;
    int                m_stopBit;
    QString            DeviceCode;             //MN
    UserDevice         *Device;
    QTimer             *TimeClock = nullptr;
    bool               normalConnection = false;          //通讯超时或未连接则表示连接异常 = false   接受到数据或连接设备时 = true
    QMutex             DataMutex;
    QMap<QString,NetData> m_vSerialData;    //QN  +  NetData
};

#endif // USERSERIALPORT_H
