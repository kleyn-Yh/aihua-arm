#ifndef USERTCPSOCKET_H
#define USERTCPSOCKET_H

#include <QTcpSocket>
#include <QTimer>
#include <QTimerEvent>
//网络数据 包含超时机制
struct NetData{
    int OverTime; //超时时间
    int ReCount; //重发次数
    QStringList vMsg;
    QString id;
    void Empty()
    {
        OverTime = 5;
        ReCount = 3;
        vMsg.clear();
    }
    NetData()
    {Empty();}
};
class UserTcpSocket : public QTcpSocket
{
    Q_OBJECT
public:
    UserTcpSocket(QObject *parent=0);
    ~UserTcpSocket();
    void setIdentification(bool flag);
    void disconnectedSocket();
    void sendMessage(const QString &msg);
signals:
    void linkerClose(UserTcpSocket *socket);
    void runningLog(const QString &log);
    void receiveMsg(const QString &msg);
    void identification(UserTcpSocket *socket,const QString &msg);
private:
    QTimer m_Timer;
    bool Identification;
    QString toServerAddress();
    QString toSocketAddress();
private slots:
    void disconnectedHandle();
    void receiveMessage();
    void timerOut();
};


#endif // USERTCPSOCKET_H
