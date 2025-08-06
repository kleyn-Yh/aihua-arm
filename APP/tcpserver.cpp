#include "tcpserver.h"
#include <QtGui>

TcpServer::TcpServer(QObject *parent) : QTcpServer(parent), timer(nullptr)
{
    network_config.net485Flag = false;
    network_config.net232Flag = false;

    connect(this, SIGNAL(newConnection()), this, SLOT(newClientHandler()));
    // 创建定时器
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &TcpServer::sendDataToClients);
    timer->start(1000);  // 每1秒发送一次数据

    startServer(PORT_SERVER);
}

TcpServer::~TcpServer()
{
    delete timer;
}

bool TcpServer::startServer(quint16 port)
{
    if(!this->listen(QHostAddress::AnyIPv4, port))
    {
        qDebug() << "TCP listen not bind:" << port;
        return false;
    }
    qDebug() << "TCPListener: Listening on port :" << port;
    return true;
}

QByteArray TcpServer::send_485ToWeather()
{
    // 创建需要发送的数据（示例数据）
    QByteArray data;
    data.append(static_cast<char>(0xFF));  // 假设是一个报文
    data.append(static_cast<char>(0x03));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x09));
    data.append(static_cast<char>(0x00));
    data.append(static_cast<char>(0x06));
    // 计算并附加CRC
    quint16 crc = calculateCRC16Modbus(data);
    data.append(static_cast<char>(crc & 0xFF));  // CRC低位
    data.append(static_cast<char>((crc >> 8) & 0xFF));  // CRC高位

    return data;
}

void TcpServer::onCHKTimerout()
{
    // 处理客户端断开连接
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket *>(sender());
    if (clientSocket) {
        quint16 port = clientSocket->peerPort();
        clientSockets.remove(port);  // 移除已断开的客户端
        if(port == PORT_485)
        {
            network_config.net485Flag = false;
        }
        else if(port == PORT_232)
        {
            network_config.net232Flag = false;
        }
        qDebug() << "Client disconnected from port" << port;
    }
    qDebug() << "network_config.net485Flag" << false;
}

quint16 TcpServer::calculateCRC16Modbus(const QByteArray &data)
{
    quint16 crc = 0xFFFF;

    for (int i = 0; i < data.size(); ++i) {
        crc ^= static_cast<quint8>(data[i]);
        for (int j = 8; j; --j) {
            if (crc & 0x0001) {
                crc >>= 1;
                crc ^= 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

bool TcpServer::checkCRC(const QByteArray &data)
{
    // CRC-16/MODBUS校验
    quint16 crc = calculateCRC16Modbus(data);
    return crc == 0x0000; // 如果CRC为0，说明校验通过
}

void TcpServer::newClientHandler()
{
    //建立TCP连接
    QTcpSocket *clientSocket = this->nextPendingConnection();

    connect(clientSocket, SIGNAL(readyRead()), this, SLOT(tcpUnPkg()));
    connect(clientSocket, SIGNAL(disconnected()), this, SLOT(clientDisConnected()));// 客户端断开连接

    // 获取客户端的端口号
    quint16 port = clientSocket->peerPort();
    clientSockets.insert(port, clientSocket);  // 存储客户端端口与套接字的映射
    if(port == PORT_485)
    {
        network_config.net485Flag = true;
    }
    else if(port == PORT_232)
    {
        network_config.net232Flag = true;
    }
    qDebug() << "新客户端连接：" << clientSocket->peerAddress().toString() << ":" << clientSocket->peerPort();
}

void TcpServer::tcpUnPkg()
{
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket *>(sender());
    if (clientSocket) {
        QByteArray data = clientSocket->readAll();
        quint16 port = clientSocket->peerPort();
        if(port == PORT_485)
        {
            if (checkCRC(data))// CRC校验
            {
                emit Rx485Data(data);
            }
        }
        else if(port == PORT_232)
        {
            if (checkCRC(data))// CRC校验
            {
                emit Rx232Data(data);
            }
        }
    }else {
        qDebug() << "Invalid socket in tcpUnPkg!";
    }
}

void TcpServer::clientDisConnected()
{
    // 处理客户端断开连接
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket *>(sender());
    if (clientSocket) {
        quint16 port = clientSocket->peerPort();
        clientSockets.remove(port);  // 移除已断开的客户端
        if(port == PORT_485)
        {
            network_config.net485Flag = false;
        }
        else if(port == PORT_232)
        {
            network_config.net232Flag = false;
        }
        qDebug() << "Client disconnected from port" << port;
    }
}

void TcpServer::sendDataToClients()
{
    QByteArray dataToSend = send_485ToWeather(); // 获取需要发送的数据

    if (clientSockets.contains(PORT_485))
    {
        QTcpSocket *clientSocket = clientSockets.value(PORT_485);
        if (clientSocket && clientSocket->isOpen()) {
            clientSocket->write(dataToSend);  // 发送数据
        }
    }
}

