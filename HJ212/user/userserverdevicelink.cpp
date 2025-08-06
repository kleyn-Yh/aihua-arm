#include "userserverdevicelink.h"
#include "HJ212/log/userlogfile.h"
#include <QHostAddress>
#include <QDebug>

UserServerDeviceLink::UserServerDeviceLink(const QString &ipaddr,int port,const QStringList &baseInfo,QWidget *parent)
    : UserRunningLog (UserRunningLog::SERVER_DEVICE,parent)
{
    ServerIPAddr = ipaddr;
    ServerPort = port;
    tcpSocket = NULL;
    if(baseInfo.count()>=4) {
        int version = baseInfo.at(0).toInt();
        QString mn = baseInfo.at(1);
        QString pw = baseInfo.at(2);
        QString st = baseInfo.at(3);

        DeviceCode = mn;
        setTitle(DeviceCode);
        Device = new UserDevice(UserDevice::Upper,mn,pw,st,version);
        Device->setVersion(version);
        //Device->initialization(ipaddr,port,mn);
        Protocol = new UserProtocol(UserProtocol::Upper,mn,pw,st,version);
        Protocol->setDevice(Device);
        Protocol->setVersion(version);

        //Protocol->setVersion(0);
        connect(Device,SIGNAL(protocolUpdateQN()),Protocol,SLOT(protocolUpdateQNHandle()));
        connect(Device,SIGNAL(protocolUnpack(QString)),Protocol,SLOT(protocolUnpackHandle(QString)));
        connect(Device,SIGNAL(DevicePackAndSend(QString,QString*,int,bool,bool)),this,SLOT(devicePackAndSendMsgHandle(QString,QString*,int,bool,bool)));

        connect(Device,SIGNAL(runningLog(QString)),this,SLOT(deviceRunningLogHandle(QString)));
        connect(Device,SIGNAL(sendMsg(QString)),this,SLOT(deviceSendMsgHandle(QString)));

        m_vNetData.clear();
        TimeClock.start(1000);
        connect(&TimeClock,SIGNAL(timeout()),this,SLOT(onTimerOut()));
    }
}


UserServerDeviceLink::~UserServerDeviceLink()
{
    stop();
}
//获取服务器监测点标识符
QString UserServerDeviceLink::identifier()
{
    return QString("%1:%2<%3>").arg(ServerIPAddr).arg(ServerPort).arg(DeviceCode);
}
//获取服务器监测点数采仪
UserDevice* UserServerDeviceLink::device()
{
    return Device;
}
//监测点数采仪初始化
void UserServerDeviceLink::initialization()
{
    //Device->initialization(ServerIPAddr,ServerPort,DeviceCode);
}
//服务器监测点链接
void UserServerDeviceLink::start(UserTcpSocket *socket)
{
    if(tcpSocket != NULL)
    {
        tcpSocket->disconnectedSocket();
    }

    tcpSocket = socket;
    SocketIPAddr = tcpSocket->peerAddress().toString();
    SocketPort = tcpSocket->peerPort();

    QString log = QString("监测点(%1<%2>)与服务器(%3)链接建立...").arg(DeviceCode) \
            .arg(toSocketAddress()).arg(toServerAddress());
    appendRunningLog(log);
    UserServerLogFile::writeLog(DeviceCode,ServerIPAddr,ServerPort,log);

    connect(tcpSocket,SIGNAL(linkerClose(UserTcpSocket*)),this,SLOT(tcpSocketLinkerCloseHandle()));
    connect(tcpSocket,SIGNAL(receiveMsg(QString)),this,SLOT(tcpSocketReceiveMsgHandle(QString)));
    emit linkerBuild(identifier(),SocketIPAddr,SocketPort);
    Device->start(); //
}
//服务器监测点断开
void UserServerDeviceLink::stop()
{
    if(tcpSocket!=NULL) {
        qDebug() << "服务器监测点断开" << DeviceCode;

        tcpSocket->disconnectFromHost();
        tcpSocket->disconnected();
        tcpSocket->disconnectedSocket();
        Device->stop(); //
    }
}
//获取服务器监测点状态
bool UserServerDeviceLink::state()
{
    if(tcpSocket!=NULL) {
        if(tcpSocket->state()==QTcpSocket::ConnectedState) {
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}
//服务器监测点发送消息
void UserServerDeviceLink::sendMessage(const QString &msg)
{
    sendMsgHandle(msg);
}

void UserServerDeviceLink::setProtocolVersion(int version)
{
    Protocol->setVersion(version);
}

QString UserServerDeviceLink::packBag(int cn, bool reply, bool split, bool updateQN)
{
    QString frame;
    Protocol->setPacketCN(cn);
    if(updateQN)
        Protocol->setPacketQN();
    Protocol->protocolPackHandle(&frame,cn,reply,split);
    return frame;
}

void UserServerDeviceLink::sendPackMsg(const QString &id, const QString &msg, bool reply, bool split)
{
    Q_UNUSED(split)
    Q_UNUSED(id)
    if(msg.size() < 950)   //数据量小于900 900 为一阵数据最大长度
    {
        if(!msg.isEmpty()) {sendMessage(msg);}
    }
    else
    {
        QString Msg = msg;
        bool ok;
        int cn = fieldExtract(Msg,"CN",&ok).toInt();

        Msg = getCP(Msg);
        QString time = fieldExtract(Msg,"DataTime",&ok);
        Msg = Msg.mid(Msg.indexOf("DataTime")+QString("DataTime").size()+time.size()+1);    //DataTime之后的数据
        if(ok)
        {
            int Pnum = Msg.size()/800 + 1;
            QStringList spitData = Msg.split(";");
            int spitNum = 0;

            for(int i=1; i<=Pnum; i++)
            {
                QString Data = QString("DataTime=%1;").arg(time);
                for(;Data.size()<800;)
                {
                    if(spitNum>=spitData.size())
                        break;
                    Data.append(spitData.at(spitNum));
                    spitNum++;
                }
                QString pumpMsg;
                Protocol->protocolPackHandleWidthPUMPPNO(&pumpMsg,Data,cn,reply,true,Pnum,i);
                if(!msg.isEmpty()) {sendMessage(pumpMsg);}
            }
        }
    }
}
//设置通讯版本
void UserServerDeviceLink::setVersion(int ver)
{
    Device->setVersion(ver);
    Protocol->setVersion(ver);
}
//断开链接槽函数
void UserServerDeviceLink::tcpSocketLinkerCloseHandle()
{
    if(tcpSocket!=NULL) {
        QString log = QString("监测点(%1<%2>)与服务器(%3)链接断开...").arg(DeviceCode) \
                .arg(toSocketAddress()).arg(toServerAddress());
        appendRunningLog(log);
        UserServerLogFile::writeLog(DeviceCode,ServerIPAddr,ServerPort,log);
        emit linkerClose(identifier());
    }
}

//接收消息槽函数
void UserServerDeviceLink::tcpSocketReceiveMsgHandle(const QString &msg)
{
    if(tcpSocket!=NULL) {
        bool ok;
        int CN = fieldExtract(msg,"CN",&ok).toInt();
        if(CN == 9011 || CN == 9012 || CN == 9013)  //回应通知命令  数据应答命令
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
        appendReceiveMsg(toSocketAddress(),msg);

        QString log = QString("Receive<%1:%2>:%3").arg(ServerIPAddr).arg(ServerPort).arg(msg);
        UserServerLogFile::writeLog(DeviceCode,ServerIPAddr,ServerPort,log);
        Device->receiveMessage(msg);
    }
}
//监测点运行日志槽函数
void UserServerDeviceLink::deviceRunningLogHandle(const QString &log)
{
    appendRunningLog(log);
}
//监测点发送消息槽函数
void UserServerDeviceLink::deviceSendMsgHandle(const QString &msg)
{
    sendMsgHandle(msg);
    //sendMessage(msg);
}

void UserServerDeviceLink::onTimerOut()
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
                    sendMsgHandle(iter.value().vMsg[i]);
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
//发送消息槽函数
void UserServerDeviceLink::sendMsgHandle(const QString &msg)
{
    if(tcpSocket!=NULL && state()) {
        QString log = QString("Send(%1:%2):%3").arg(ServerIPAddr).arg(ServerPort).arg(msg);
        UserServerLogFile::writeLog(DeviceCode,ServerIPAddr,ServerPort,log);
        tcpSocket->sendMessage(msg);
        appendSendMsg(toSocketAddress(),msg);
        bool ok1,ok2,ok3,ok4,ok5;

        QString QN = fieldExtract(msg,"QN",&ok1);
        QString CN = fieldExtract(msg,"CN",&ok2);
        Device->setLastSendCommand(CN.toInt());              //设置上一次执行的命令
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
                //data.id = id;
                data.vMsg << msg;       //未考虑 分包数据
                DataMutex.lock();
                m_vNetData.insert(QN,data);
                DataMutex.unlock();
                qDebug() << "append map" << QN << CN;
            }
            else if( m_vNetData.find(QN) != m_vNetData.end() && (ok4 && ok5) ){ //不是第一次添加的分包数据
                //DataMutex.lock();
                QMap<QString,NetData>::iterator data = m_vNetData.find(QN);
                if(data.value().vMsg.size() < PNUM.toInt()) //避免重复添加
                {
                    data.value().vMsg << msg;
                    qDebug() << "append PNUM map" << QN << CN << data.value().vMsg.size()  << PNUM;
                }
                // DataMutex.unlock();
            }
        }
    }
}
//打包并发送数据
void UserServerDeviceLink::devicePackAndSendMsgHandle(QString id,QString *msg, int cn, bool reply, bool split)
{
    *msg = packBag(cn,reply,split);
    sendPackMsg(id,*msg,reply,split);
}

//
QString UserServerDeviceLink::toServerAddress()
{
    return QString("%1:%2").arg(ServerIPAddr).arg(ServerPort);
}
//
QString UserServerDeviceLink::toSocketAddress()
{
    return QString("%1:%2").arg(SocketIPAddr).arg(SocketPort);
}
