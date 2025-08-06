#ifndef TCPSERVER_H
#define TCPSERVER_H

#include <QtCore>
#include <QTcpServer>
#include <QTcpSocket>
#include <QHostAddress>
#include <QObject>
#include <QString>
#include <QDebug>
#include <QMap>

#define PORT_485 26
#define PORT_232 27
#define PORT_SERVER 1650
//网络配置信息
typedef struct
{
    bool net485Flag;

    bool net232Flag;

} NETWORK_CONFIG;

class TcpServer : public QTcpServer
{
    Q_OBJECT
public:
    explicit TcpServer(QObject *parent = nullptr);

    ~TcpServer();

    bool startServer(quint16 port);

signals:
    void receivedData(const QByteArray &data);

    void Rx485Data(const QByteArray &data);

    void Rx232Data(const QByteArray &data);

private slots:
    void newClientHandler();

    void tcpUnPkg();

    void clientDisConnected();

    void sendDataToClients();          // 定时发送数据给客户端

    QByteArray send_485ToWeather(void);

    void onCHKTimerout();
private:

    QMap<quint16, QTcpSocket*> clientSockets;  // 存储客户端的端口号与套接字映射

    QTimer *timer;                     // 定时器，用于定时发送数据

    NETWORK_CONFIG network_config;
private:
    quint16 calculateCRC16Modbus(const QByteArray &data);

    bool checkCRC(const QByteArray &data);
};

#endif // TCPSERVER_H
