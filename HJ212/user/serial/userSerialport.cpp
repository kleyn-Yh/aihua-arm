#include "userSerialport.h"
#include <QDebug>
#include <HJ212/log/userlogfile.h>

UserSerialPort::UserSerialPort(const QString &mn,const QString &portName,int baud,int dataBit,int Parity,int stopBit,QWidget *parent)
    : UserRunningLog(UserRunningLog::CLIENT_LINKER,parent)
{

    m_SerialPortName = portName;
    m_baud = baud;
    m_dataBit = dataBit;
    m_Parity = Parity;
    m_stopBit = stopBit;
    DeviceCode = mn;
    m_DataRecData.clear();
    m_bSerialComAlive = false;

    // openSerialPort();
    //    //QThread
    //    m_UserSerialPort = new QThread();
    //    this->moveToThread(m_UserSerialPort);
    //    connect(m_UserSerialPort,SIGNAL(started()),this,SLOT(initSerialThread()));
    //    connect(m_UserSerialPort,SIGNAL(finished()),this,SLOT(CloseSerialThread()));
    //    ////connect(m_LISDataThread,SIGNAL(finished()),this,SLOT(deleteLater()));
    //    m_UserSerialPort->start();
    qDebug() << "UserSerialPort" << QThread::currentThreadId();
}

UserSerialPort::~UserSerialPort()
{
    //    m_UserSerialPort->quit();
    //    m_UserSerialPort->wait();
    CloseSerialThread();
    qDebug() << "~UserSerialPort" << QThread::currentThreadId();
}

void UserSerialPort::initSerialThread()
{
    openSerialPort();
}

void UserSerialPort::openSerialPort()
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
void UserSerialPort::CloseSerialThread()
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

//获取客户端链接槽标识符 如399435XDLXG028<COM6:115200>
QString UserSerialPort::identifier()
{
    return QString("%1<%2:%3>").arg(DeviceCode).arg(m_SerialPortName).arg(QString::number(m_baud));
}
//
UserDevice* UserSerialPort::device()
{
    return Device;
}
//启用客户端链接槽
void UserSerialPort::start()
{
    if (m_SerialCom) {
        CloseSerialThread();
    }
    openSerialPort();
}
//关闭客户端链接槽
void UserSerialPort::stop()
{
    CloseSerialThread();
}
//获取串口连接状态
bool UserSerialPort::state()
{
    return m_bSerialComAlive;
}
//发送消息
void UserSerialPort::sendMessage(const QString &msg)
{
    if (m_SerialCom == NULL || !m_SerialCom->isOpen()) {
        return;
    }

    QString log = QString("Send(%1:%2):%3").arg(m_SerialPortName).arg(QString::number(m_baud)).arg(msg);
    UserClientLogFile::writeLog(DeviceCode,m_SerialPortName,m_baud,log);
    sendSerialData(msg);
    appendSendMsg(toAddress(),msg);
    emit sendMsg(identifier(),msg);
}

void UserSerialPort::readSerialData()            //读取串口数据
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
    m_DataRecLock.unlock();

    QString msg = m_DataRecData;
    while(1)
    {
        QString frame = judgetDataIsOk(msg);
        if(!frame.isEmpty())
        {
            bool ok = false;
            int CN = fieldExtract(frame,"CN",&ok).toInt();
            if(CN == 9013 || CN == 9014)  //回应通知命令  数据应答命令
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
            UserClientLogFile::writeLog(DeviceCode,m_SerialPortName,m_baud,log);
            appendReceiveMsg(toAddress(),frame);
            //qDebug() << log;
            emit receiveMsg(identifier(),frame);
            m_DataRecData = msg.mid(msg.indexOf(frame)+frame.size());
            msg = msg.mid(msg.indexOf(frame)+frame.size());
        }
        else
            break;
    }
}

void UserSerialPort::sendSerialData(QString sendData)            //发送串口数据
{
    if (m_SerialCom == NULL || !m_SerialCom->isOpen()) {
        return;
    }
    m_SerialCom->write(sendData.toLatin1());
    // qDebug() << "sendSerialData" << QThread::currentThreadId() <<  sendData;
}

QString UserSerialPort::judgetDataIsOk(const QString &buffer)
{
    QString frame = "";
    int head = buffer.indexOf("##",0,Qt::CaseSensitive);
    int tail = buffer.indexOf("\r\n",0,Qt::CaseSensitive);
    if((head != -1)&&(tail != -1)) {
        frame = buffer.mid(head,tail+2-head);
    }
    return frame;
}

void UserSerialPort::sendMsgHandle(const QString &id, const QString &msg)
{
    if (m_SerialCom == NULL || !m_SerialCom->isOpen()) {
        return;
    }
    if(id==identifier() && m_bSerialComAlive) {
        QString log = QString("Send(%1:%2):%3").arg(m_SerialPortName).arg(QString::number(m_baud)).arg(msg);
        UserClientLogFile::writeLog(DeviceCode,m_SerialPortName,m_baud,log);
        appendSendMsg(toAddress(),msg);
        sendSerialData(msg);
        bool ok1,ok2,ok3,ok4,ok5;

        QString QN = fieldExtract(msg,"QN",&ok1);
        QString CN = fieldExtract(msg,"CN",&ok2);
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
                data.id = id;
                data.vMsg << msg;       //未考虑 分包数据
                DataMutex.lock();
                m_vSerialData.insert(QN,data);
                DataMutex.unlock();
                qDebug() << "append map" << QN << CN;
            }
            else if( m_vSerialData.find(QN) != m_vSerialData.end() && (ok4 && ok5) ){ //不是第一次添加的分包数据
                DataMutex.lock();
                QMap<QString,NetData>::iterator data = m_vSerialData.find(QN);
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
void UserSerialPort::onTimerOut()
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
                    sendMsgHandle(iter.value().id,iter.value().vMsg[i]);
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
QString UserSerialPort::toAddress()
{
    return  QString("%1:%2").arg(m_SerialPortName).arg(QString::number(m_baud));
}




