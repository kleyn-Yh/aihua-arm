#include "userclientsocketlink.h"
//#include "../source/files/userclientdatabasefile.h"
#include "HJ212/log/userlogfile.h"
#include <QDebug>

UserClientSocketLink::UserClientSocketLink(const QString &mn,const QString &ipaddr,int port,QWidget *parent)
    : UserRunningLog(UserRunningLog::CLIENT_LINKER,parent)
{
    setTitle(ipaddr,port);
    ServerIPAddr = ipaddr;
    ServerPort = port;
    DeviceCode = mn;
    Device = NULL;
    tcpClient = new UserTcpClient(ipaddr,port);

    connect(tcpClient,SIGNAL(runningLog(QString)),this,SLOT(tcpClientRunningLogHandle(QString)));
    connect(tcpClient,SIGNAL(linkerBuild(QString,int)),this,SLOT(tcpClientLinkerBuildHandle(QString,int)));
    connect(tcpClient,SIGNAL(linkerClose()),this,SLOT(tcpClientLinkerCloseHandle()));
    connect(tcpClient,SIGNAL(receiveMsg(QString)),this,SLOT(tcpClientReceiveMsgHandle(QString)));

    m_vNetData.clear();
    TimeClock.start(1000);
    connect(&TimeClock,SIGNAL(timeout()),this,SLOT(onTimerOut()));
}

UserClientSocketLink::~UserClientSocketLink()
{
    stop();
}
//获取客户端链接槽标识符 如399435XDLXG028<127.0.0.1:8095>
QString UserClientSocketLink::identifier()
{
    return QString("%1<%2:%3>").arg(DeviceCode).arg(ServerIPAddr).arg(ServerPort);
}
//
UserDevice* UserClientSocketLink::device()
{
    return Device;
}
//启用客户端链接槽
void UserClientSocketLink::start()
{
    tcpClient->startSocket();
}
//关闭客户端链接槽
void UserClientSocketLink::stop()
{
    tcpClient->stopSocket();
}
//获取客户端槽状态
bool UserClientSocketLink::state()
{
    return tcpClient->stateSocket();
}
//发送消息
void UserClientSocketLink::sendMessage(const QString &msg)
{
    if(tcpClient->stateSocket()) {
        QString log = QString("Send(%1:%2):%3").arg(ServerIPAddr).arg(ServerPort).arg(msg);
        UserClientLogFile::writeLog(DeviceCode,ServerIPAddr,ServerPort,log);
        appendSendMsg(toAddress(),msg);
        tcpClient->sendMsg(msg);
        emit sendMsg(identifier(),msg);
    }
}
//发送消息槽函数
void UserClientSocketLink::sendMsgHandle(const QString &id,const QString &msg)
{
    if(id==identifier() && tcpClient->stateSocket()) {
        QString log = QString("Send(%1:%2):%3").arg(ServerIPAddr).arg(ServerPort).arg(msg);
        UserClientLogFile::writeLog(DeviceCode,ServerIPAddr,ServerPort,log);
        appendSendMsg(toAddress(),msg);
        tcpClient->sendMsg(msg);
        bool ok1,ok2,ok3,ok4,ok5;

        QString QN = fieldExtract(msg,"QN",&ok1);
        QString CN = fieldExtract(msg,"CN",&ok2);
        int Flag = fieldExtract(msg,"Flag",&ok3).toInt();    //Flag 第1位是1 则需要等待回复
        QString PNUM = fieldExtract(msg,"PNUM",&ok4);        //总页数
        QString PNO = fieldExtract(msg,"PNO",&ok5);          //当前页数
        //当通讯正常时 添加超时机制 避免多次添加
        if(getbit(Flag,0) && normalConnection && ok1)
        {
            if( m_vNetData.find(QN) == m_vNetData.end() )   //第一添加
            {
                NetData data;
                qDebug() << "retry" << Device->reCount() << Device->overTime();
                data.ReCount = Device->reCount();
                data.OverTime = Device->overTime();
                data.id = id;
                data.vMsg << msg;       //未考虑 分包数据
                DataMutex.lock();
                m_vNetData.insert(QN,data);
                DataMutex.unlock();
                qDebug() << "append map" << QN << CN;
            }
            else if( m_vNetData.find(QN) != m_vNetData.end() && (ok4 && ok5) ){ //不是第一次添加的分包数据
                DataMutex.lock();
                QMap<QString,NetData>::iterator data = m_vNetData.find(QN);
                if(data.value().vMsg.size() < PNUM.toInt()) //避免重复添加
                {
                    data.value().vMsg << msg;
                    qDebug() << "append PUMO=P map" << QN << CN << data.value().vMsg.size()  << PNUM;
                }
                DataMutex.unlock();
            }
        }
    }
}
//运行日志槽函数
void UserClientSocketLink::tcpClientRunningLogHandle(const QString &log)
{
    UserClientLogFile::writeLog(DeviceCode,ServerIPAddr,ServerPort,log);
    appendRunningLog(log);
    emit runningLog(identifier(),log);
}
//链接成功槽函数
void UserClientSocketLink::tcpClientLinkerBuildHandle(const QString &ipaddr,int port)
{
    normalConnection = true;
    emit linkerBuild(identifier(),ipaddr,port);
}
//断开链接槽函数
void UserClientSocketLink::tcpClientLinkerCloseHandle()
{
    normalConnection = false;
    emit linkerClose(identifier());
}

//接收消息槽函数
void UserClientSocketLink::tcpClientReceiveMsgHandle(const QString &msg)
{
    bool ok;
    int CN = fieldExtract(msg,"CN",&ok).toInt();
    if(CN == 9013 || CN == 9014)  //回应通知命令  数据应答命令
    {
        QString QN = fieldExtract(msg,"QN",&ok);
        DataMutex.lock();
        QMap<QString, NetData>::iterator iter = m_vNetData.begin();
        while (iter != m_vNetData.end()) {
            if(iter.key() == QN) {
                qDebug() << "删除超时队列" << QN;
                iter = m_vNetData.erase(iter);  //Removes the (key, value) pair pointed to by the iterator pos from the map, and returns an iterator to the next item in the map.
                continue;
            }
            else {
                iter++;
            }
        }
        DataMutex.unlock();
    }

    normalConnection = true;
    QString log = QString("Receive<%1:%2>:%3").arg(ServerIPAddr).arg(ServerPort).arg(msg);
    UserClientLogFile::writeLog(DeviceCode,ServerIPAddr,ServerPort,log);
    appendReceiveMsg(toAddress(),msg);
    emit receiveMsg(identifier(),msg);
}

void UserClientSocketLink::onTimerOut()
{
    DataMutex.lock();
    QMap<QString, NetData>::iterator iter = m_vNetData.begin();
    while (iter != m_vNetData.end())
    {
        qDebug() << "Iterator " << iter.key() << ":" << iter.value().ReCount << iter.value().OverTime; // 迭代器
        if(iter.value().ReCount > 0)
        {
            if(iter.value().OverTime > 0)
            {
                iter.value().OverTime--;
            }
            if(iter.value().OverTime == 0)
            {
                iter.value().ReCount--;     //重发次数
                iter.value().OverTime = Device->overTime();  //重新计时
                for(int i=0; i<iter.value().vMsg.size(); i++)
                {
                    DataMutex.unlock();     //避免死锁
                    sendMsgHandle(iter.value().id,iter.value().vMsg[i]);
                    DataMutex.lock();
                }
            }
        }
        if(iter.value().ReCount == 0)
        {
            iter = m_vNetData.erase(iter);  //Removes the (key, value) pair pointed to by the iterator pos from the map, and returns an iterator to the next item in the map.
            normalConnection = false;

            continue;
        }
        else
        {
            iter++;
        }
    }
    DataMutex.unlock();
}

QString UserClientSocketLink::toAddress()
{
    return  QString("%1:%2").arg(ServerIPAddr).arg(ServerPort);
}


