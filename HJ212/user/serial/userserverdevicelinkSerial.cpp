#include "userserverdevicelinkSerial.h"
#include "HJ212/log/userlogfile.h"
#include <QHostAddress>
#include <QDebug>

UserServerDeviceLinkSerial::UserServerDeviceLinkSerial(QStringList baseInfo,QStringList vSerialInfo,QWidget *parent)
    : UserRunningLog (UserRunningLog::SERVER_DEVICE,parent)
{
    m_SerialPortName = vSerialInfo.at(0);
    m_baud = vSerialInfo.at(1).toInt();
    m_dataBit = vSerialInfo.at(2).toInt();
    m_Parity = vSerialInfo.at(3).toInt();
    m_stopBit = vSerialInfo.at(4).toInt();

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

        m_vSerialData.clear();
    }
}

UserServerDeviceLinkSerial::~UserServerDeviceLinkSerial()
{
    stop();
}
//获取服务器监测点标识符
QString UserServerDeviceLinkSerial::identifier()
{
    return QString("%1<%2:%3>").arg(DeviceCode).arg(m_SerialPortName).arg(QString::number(m_baud));
}
//获取服务器监测点数采仪
UserDevice* UserServerDeviceLinkSerial::device()
{
    return Device;
}
//监测点数采仪初始化
void UserServerDeviceLinkSerial::initialization()
{
    //Device->initialization(ServerIPAddr,ServerPort,DeviceCode);
}
//服务器监测点链接
void UserServerDeviceLinkSerial::start()
{
    QString log = QString("监测点(%1)与服务器(%2)链接建立...").arg(DeviceCode) \
            .arg(toAddress());
    appendRunningLog(log);
    UserServerLogFile::writeLog(DeviceCode,m_SerialPortName,m_baud,log);

    openSerialPort();
    Device->start(); //
}
//服务器监测点断开
void UserServerDeviceLinkSerial::stop()
{
    CloseSerial();
    Device->stop(); //
}
//获取服务器监测点状态
bool UserServerDeviceLinkSerial::state()
{
    return  m_bSerialComAlive;
}
//服务器监测点发送消息
void UserServerDeviceLinkSerial::sendMessage(const QString &msg)
{
    sendMsgHandle(msg);
}

void UserServerDeviceLinkSerial::setProtocolVersion(int version)
{
    Protocol->setVersion(version);
}

QString UserServerDeviceLinkSerial::packBag(int cn, bool reply, bool split, bool updateQN)
{
    QString frame;
    Protocol->setPacketCN(cn);
    if(updateQN)
        Protocol->setPacketQN();
    Protocol->protocolPackHandle(&frame,cn,reply,split);
    return frame;
}

void UserServerDeviceLinkSerial::sendPackMsg(const QString &id, const QString &msg, bool reply, bool split)
{
    Q_UNUSED(split)
    Q_UNUSED(id)
    if(msg.size() < 1000)   //数据量小于900 900 为一阵数据最大长度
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
void UserServerDeviceLinkSerial::setVersion(int ver)
{
    Device->setVersion(ver);
    Protocol->setVersion(ver);
}
//监测点运行日志槽函数
void UserServerDeviceLinkSerial::deviceRunningLogHandle(const QString &log)
{
    appendRunningLog(log);
}
//监测点发送消息槽函数
void UserServerDeviceLinkSerial::deviceSendMsgHandle(const QString &msg)
{
    sendMsgHandle(msg);
    //sendMessage(msg);
}
void UserServerDeviceLinkSerial::onTimerOut()
{
    DataMutex.lock();
    QMap<QString, NetData>::iterator iter = m_vSerialData.begin();
    while (iter != m_vSerialData.end())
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
            iter = m_vSerialData.erase(iter);  //Removes the (key, value) pair pointed to by the iterator pos from the map, and returns an iterator to the next item in the map.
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
void UserServerDeviceLinkSerial::sendMsgHandle(const QString &msg)
{
    if (m_SerialCom == NULL || !m_SerialCom->isOpen()) {
        return;
    }
    if(state()) {
        QString log = QString("Send(%1:%2):%3").arg(m_SerialPortName).arg(QString::number(m_baud)).arg(msg);
        UserServerLogFile::writeLog(DeviceCode,m_SerialPortName,m_baud,log);
        appendSendMsg(toAddress(),msg);
        m_SerialCom->write(msg.toLatin1());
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
            if( m_vSerialData.find(QN) == m_vSerialData.end() )   //第一添加
            {
                NetData data;
                qDebug() << "retry" << Device->reCount() << Device->overTime();
                data.ReCount = Device->reCount();
                data.OverTime = Device->overTime();
                //data.id = id;
                data.vMsg << msg;       //未考虑 分包数据
                DataMutex.lock();
                m_vSerialData.insert(QN,data);
                DataMutex.unlock();
                qDebug() << "append map" << QN << CN;
            }
            else if( m_vSerialData.find(QN) != m_vSerialData.end() && (ok4 && ok5) ){ //不是第一次添加的分包数据
                //DataMutex.lock();
                QMap<QString,NetData>::iterator data = m_vSerialData.find(QN);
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
void UserServerDeviceLinkSerial::devicePackAndSendMsgHandle(QString id,QString *msg, int cn, bool reply, bool split)
{
    *msg = packBag(cn,reply,split);
    sendPackMsg(id,*msg,reply,split);
}

/******************串口****************/
void UserServerDeviceLinkSerial::CloseSerial()
{
    qDebug() << "CloseSerialThread";
    if (TimeClock) {
        delete TimeClock;
        TimeClock = nullptr;
    }
    if (m_SerialCom == NULL) {
        return;
    }

    m_SerialCom->close();
    m_SerialCom->deleteLater();
    delete m_SerialCom;
    m_SerialCom = nullptr;
    normalConnection = false;
}

void UserServerDeviceLinkSerial::readSerialData()
{
    if (m_SerialCom == NULL || !m_SerialCom->isOpen()) {
        return;
    }
    if (m_SerialCom->bytesAvailable() <= 0) {
        return;
    }

    m_DataRecLock.lock();
    QByteArray data = m_SerialCom->readAll();
    qDebug() << "readSerialData" << data;
    m_DataRecData.append(data);

    QString msg = m_DataRecData;
    while(1)
    {
        QString frame = judgetDataIsOk(msg);
        //        qDebug() << "Frame: ***********" << frame;
        //        if(frame.isEmpty())
        //            qDebug() << "msg: ***********" << msg;
        if(!frame.isEmpty())
        {
            bool ok = false;
            int CN = fieldExtract(frame,"CN",&ok).toInt();
            if(CN == 9011 || CN == 9012 || CN == 9013)  //回应通知命令  数据应答命令
            {
                QString QN = fieldExtract(frame,"QN",&ok);
                DataMutex.lock();
                QMap<QString, NetData>::iterator iter = m_vSerialData.begin();
                while (iter != m_vSerialData.end()) {
                    if(iter.key() == QN) {
                        qDebug() << "删除超时队列" << QN;
                        iter = m_vSerialData.erase(iter);  //Removes the (key, value) pair pointed to by the iterator pos from the map, and returns an iterator to the next item in the map.
                        continue;
                    }
                    else {
                        iter++;
                    }
                }
                DataMutex.unlock();
            }

            normalConnection = true;
            QString log = QString("Receive(%1:%2):%3").arg(m_SerialPortName).arg(QString::number(m_baud)).arg(frame);
            UserServerLogFile::writeLog(DeviceCode,m_SerialPortName,m_baud,log);
            appendReceiveMsg(toAddress(),frame);
            //qDebug() << log;
            //emit receiveMsg(identifier(),msg);
            Device->receiveMessage(frame);
            m_DataRecData = msg.mid(msg.indexOf(frame)+frame.size());
            msg = msg.mid(msg.indexOf(frame)+frame.size());
        }
        else
            break;
    }
    m_DataRecLock.unlock();
}

void UserServerDeviceLinkSerial::openSerialPort()
{
    if(m_SerialCom == NULL)
        m_SerialCom = new QextSerialPort(m_SerialPortName, QextSerialPort::EventDriven);//Polling 异步读写 EventDriven 同步读写
    m_bSerialComAlive = m_SerialCom->open(QIODevice::ReadWrite);
    qDebug() << "UserSerialPort serialcom" << m_bSerialComAlive;
    if (m_bSerialComAlive) {
        //清空缓冲区
        m_SerialCom->flush();
        //设置波特率
        m_SerialCom->setBaudRate(BAUD115200); //QtWarningMsg: QextSerialPort Portability Warning: Windows does not support baudRate 115200
        //设置数据位
        m_SerialCom->setDataBits(DATA_8);
        //设置校验位
        m_SerialCom->setParity(PAR_NONE);
        //设置停止位
        m_SerialCom->setStopBits(STOP_1);
        m_SerialCom->setFlowControl(FLOW_OFF);
        //m_SerialCom->setTimeout(10); //setTimeout(long millisec)函数POSIX平台和win平台上有不同的表现,该函数在QextSerialPort::EventDriven模式下不起作用.
        connect(m_SerialCom,SIGNAL(readyRead()),this,SLOT(readSerialData()));
    }
    else
    {
        m_SerialCom->close();
        delete m_SerialCom;
        m_SerialCom = NULL;
    }
    normalConnection = m_bSerialComAlive;

    m_vSerialData.clear();
    if(TimeClock)
    {
        TimeClock->stop();
        disconnect(TimeClock,SIGNAL(timeout()),this,SLOT(onTimerOut()));
        delete TimeClock;
    }
    TimeClock = new QTimer();
    TimeClock->start(1000);
    connect(TimeClock,SIGNAL(timeout()),this,SLOT(onTimerOut()));

}
QString UserServerDeviceLinkSerial::judgetDataIsOk(const QString &buffer)
{
    QString frame;
    frame.clear();
    int head = buffer.indexOf("##",0,Qt::CaseSensitive);
    int tail = buffer.indexOf("\r\n",0,Qt::CaseSensitive);
    if((head != -1)&&(tail != -1)) {
        frame = buffer.mid(head,tail+2-head);
    }
    return frame;
}
QString UserServerDeviceLinkSerial::toAddress()
{
    return  QString("%1:%2").arg(m_SerialPortName).arg(QString::number(m_baud));
}

