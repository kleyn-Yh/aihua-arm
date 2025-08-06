#include "userclientdevice.h"
//#include "../source/files/userclientlogfile.h"
#include <QDebug>

UserClientDevice::UserClientDevice(const QStringList &baseInfo,QWidget *parent)
    : UserRunningLog(UserRunningLog::CLIENT,parent)
{
    if(baseInfo.count()>=4) {
        int version = baseInfo.at(0).toInt();
        QString mn = baseInfo.at(1);
        QString pw = baseInfo.at(2);
        QString st = baseInfo.at(3);
        qDebug() << "mn" << mn << "pw" << pw << "st" << st << "version" << version;
        DeviceCode = mn;            //数采仪编码
        setTitle(DeviceCode);
        Device = new UserDevice(UserDevice::Lower,mn,pw,st,version);         //数采仪设备
        Device->initialization(mn);
        Device->setVersion(version);
        Protocol = new UserProtocol(UserProtocol::Lower,mn,pw,st,version);   //环保国标协议
        Protocol->setDevice(Device);
        Protocol->setVersion(version);

        connect(Device,SIGNAL(protocolUpdateQN()),Protocol,SLOT(protocolUpdateQNHandle()));
        connect(Device,SIGNAL(protocolUnpack(QString)),Protocol,SLOT(protocolUnpackHandle(QString)));
        connect(Device,SIGNAL(DevicePackAndSend(QString,QString*,int,bool,bool)),this,SLOT(devicePackAndSendMsgHandle(QString,QString*,int,bool,bool)));
        connect(Device,SIGNAL(runningLog(QString)),this,SLOT(deviceRunningLogHandle(QString)));


        connect(&m_TimerManager,SIGNAL(timeout()),this,SLOT(onTimeOut()));
        m_TimerManager.start(1000);
    }
}

UserClientDevice::~UserClientDevice()
{
    stop();
}
//获取数采仪唯一标识
QString UserClientDevice::identifier()
{
    return QString("%1").arg(DeviceCode);
}
//获取数采仪
UserDevice* UserClientDevice::device()
{
    return Device;
}
//数采仪初始化
void UserClientDevice::initialization()
{
    Device->initialization(DeviceCode);
}
//数采仪上电运行
void UserClientDevice::start()
{
    appendRunningLog(QString("客户端(%1)启动...").arg(DeviceCode));
    Device->start();
}
//数采仪掉电关机
void UserClientDevice::stop()
{
    appendRunningLog(QString("客户端(%1)关闭...").arg(DeviceCode));
    Device->stop();
}
//数采仪状态
bool UserClientDevice::state()
{
    return Device->state();
}
//设置数采仪链接槽唯一标识列表
void UserClientDevice::setChildIdentifirtList(const QStringList &list)
{
    //qDebug() << "setChildIdentifirtList" << list;
    ConnectIDList = list;
    for(int i=0;i<ConnectIDList.count();i++) {
        ConnectStateList.append(false);
    }
}

/******************************打包发送数据*****************************/
//打包数据
QString UserClientDevice::packBag(int cn,bool reply,bool split,bool updateQN)
{
    QString frame;
    if(cn == 2011)
        Device->setRealDataTime(QDateTime::currentDateTime());
    if(cn == 2051)
        Device->setMinuteDataTime(QDateTime::currentDateTime());
    if(cn == 2061)
        Device->setHourDataTime(QDateTime::currentDateTime());
    if(cn == 2031)
        Device->setDayDataTime(QDateTime::currentDateTime());
    Protocol->setPacketCN(cn);
    if(updateQN)
        Protocol->setPacketQN();
    Protocol->protocolPackHandle(&frame,cn,reply,split);
    return frame;
}
//给指定服务器发送打包数据
void UserClientDevice::sendPackMsg(const QString & id, const QString & msg,bool reply,bool split)
{
    Q_UNUSED(split)
    if(msg.size() < 950)   //数据量小于900 900 为一阵数据最大长度
    {
        if(!msg.isEmpty()) {emit sendMsg(id,msg);}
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
                if(!msg.isEmpty()) {emit sendMsg(id,pumpMsg);}
            }
        }
    }
}
//给所以服务器发送打包数据
void UserClientDevice::sendPackMsg(const QString &msg,bool reply,bool split)
{
    for(int i=0;i<ConnectIDList.count();i++)
        sendPackMsg(ConnectIDList.at(i),msg,reply,split);
}
//设置版本号
void UserClientDevice::setVersion(int ver)
{
    Device->setVersion(ver);
    Protocol->setVersion(ver);
}
//打包并发送数据
void UserClientDevice::devicePackAndSendMsgHandle(QString id,QString *msg, int cn, bool reply, bool split)
{
    *msg = packBag(cn,reply,split);
    sendPackMsg(id,*msg,reply,split);
}

/************在输入框显示通讯状态 send recvice log connect disconnet***************/
//链接槽链接链接槽函数
void UserClientDevice::socketLinkerBuildHandle(const QString &id,const QString &ipaddr,int port)
{
    for(int i=0;i<ConnectIDList.count();i++) {
        if(ConnectIDList.at(i)==id) {
            ConnectStateList.replace(i,true);
            emit linkerBuild(id,ipaddr,port);
        }
    }
}
//链接槽链接断开槽函数
void UserClientDevice::socketLinkerCloseHandle(const QString &id)
{
    for(int i=0;i<ConnectIDList.count();i++) {
        if(ConnectIDList.at(i)==id) {
            ConnectStateList.replace(i,false);
            emit linkerClose(id);
        }
    }
}
//链接槽运行日志槽函数，该函数用于处理从指定链接槽产生的日志信息
void UserClientDevice::socketRunningLogHandle(const QString &id,const QString &log)
{
    if(ConnectIDList.contains(id)) {
        //UserClientLogFile::writeLog(identifier(),log);
        appendRunningLog(log);
    }
}
//链接槽接收消息槽函数，该函数用于处理指定链接槽接收的消息
void UserClientDevice::socketReceiveMsgHandle(const QString &id,const QString &msg)
{
    if(ConnectIDList.contains(id)) {
        int ps = id.indexOf('<',0)+1;
        int pe = id.indexOf('>',0);
        if(ps!=-1 && pe!=-1) {
            QString address = id.mid(ps,pe-ps);
            QString log = QString("Receive(%1):%2").arg(address).arg(msg);
            //UserClientLogFile::writeLog(identifier(),log);
            appendReceiveMsg(address,msg);
            Device->receiveMessage(id,msg);
            //处理接收消息
        }
    }
}
//链接槽发送消息槽函数，该函数用于处理指定链接槽主动发送的消息
void UserClientDevice::socketSendMsgHandle(const QString &id,const QString &msg)
{
    if(ConnectIDList.contains(id)) {
        int index = ConnectIDList.indexOf(id);
        if(ConnectStateList.at(index)) {
            int ps = id.indexOf('<',0)+1;
            int pe = id.indexOf('>',0);
            if(ps!=-1 && pe!=-1) {
                QString address = id.mid(ps,pe-ps);
                QString log = QString("Send(%1):%2").arg(address).arg(msg);
                //UserClientLogFile::writeLog(identifier(),log);
                appendSendMsg(address,msg);
            }
        }
    }
}
//数采仪运行日志槽函数
void UserClientDevice::deviceRunningLogHandle(const QString &log)
{
    //UserClientLogFile::writeLog(identifier(),log);
    appendRunningLog(log);
}

//定时读取数据保存到数据库并上次实时数据 分钟数据 小时数据 日数据 周数据 月数据
void UserClientDevice::onTimeOut()
{
    static int clock = 0;
    clock++;

    //实时数据
    if(clock%Device->realCycle() == 0)
    {
        /******************/
        //传入数据到数据库 数据库触发器直接更改 小时 日 周 月 数据库以及时间
        //写入完成
        /******************/
        //for(int i=0;i<ConnectIDList.count();i++)
        //    sendPackMsg(2011,Device->packMsg(2011));

        //sendMessage(packBag(2011).replace("\n","\r\n"));
    }
    if(clock%(Device->minCycle() * 60) == 0)
    {
        //        for(int i=0;i<ConnectIDList.count();i++)
        //            Device->sendDeviceData(ConnectIDList.at(i),2051);
    }
    //qDebug() << "onTimeout" << clock << Device->realCycle() << Device->minCycle() * 60;
}


