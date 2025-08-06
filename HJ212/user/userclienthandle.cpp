#include "HJ212/user/userclienthandle.h"
#include <QMessageBox>
#include <QGridLayout>
#include <QVBoxLayout>

UserClientHandle::UserClientHandle(QStringList baseInfo, QList<QPair<QString,int>> vSocketInfo, QWidget *parent)
{
    QGridLayout *mainLayout = new QGridLayout();
    mainLayout->setSpacing(15);
    mainLayout->setMargin(5);
    setLayout(mainLayout);

    QString version = baseInfo.at(0);
    QString mn = baseInfo.at(1);
    QString pw = baseInfo.at(2);
    QString st = baseInfo.at(3);

    device = new UserClientDevice(baseInfo);
    //mainLayout->addWidget(device);

    QList<QStringList> serverList;

    for(int i=0; i<vSocketInfo.size(); i++)
    {
        qDebug() << "Iterator " << vSocketInfo.at(i).first << ":" << vSocketInfo.at(i).second; // 迭代器  ip port
        UserClientSocketLink *socket = new UserClientSocketLink(mn,vSocketInfo.at(i).first,vSocketInfo.at(i).second);
        m_vSocket.append(socket);
        serverList << (QStringList()<<version<<vSocketInfo.at(i).first<<QString::number(vSocketInfo.at(i).second));
    }
    //开始
    for(int i=0; i<m_vSocket.size(); i++)
    {
        UserClientSocketLink *socket = m_vSocket.at(i);
        connect(socket,SIGNAL(linkerBuild(QString,QString,int)),device,SLOT(socketLinkerBuildHandle(QString,QString,int)));
        connect(socket,SIGNAL(linkerClose(QString)),device,SLOT(socketLinkerCloseHandle(QString)));
        connect(socket,SIGNAL(runningLog(QString,QString)),device,SLOT(socketRunningLogHandle(QString,QString)));
        connect(socket,SIGNAL(receiveMsg(QString,QString)),device,SLOT(socketReceiveMsgHandle(QString,QString)));
        connect(socket,SIGNAL(sendMsg(QString,QString)),device,SLOT(socketSendMsgHandle(QString,QString)));
        connect(device,SIGNAL(sendMsg(QString,QString)),socket,SLOT(sendMsgHandle(QString,QString)));
        socket->setDevice(device->device());
        socket->start();
        mainLayout->addWidget(socket);
    }
    startDevice(mn,serverList);
}

UserClientHandle::UserClientHandle(QStringList baseInfo, QStringList vSerialInfo, QWidget *parent)
{
//    QGridLayout *mainLayout = new QGridLayout();
//    mainLayout->setSpacing(15);
//    mainLayout->setMargin(5);
//    setLayout(mainLayout);

//    QString version = baseInfo.at(0);
//    QString mn = baseInfo.at(1);
//    QString pw = baseInfo.at(2);
//    QString st = baseInfo.at(3);

//    device = new UserClientDevice(baseInfo);
//    //mainLayout->addWidget(device);

//    QList<QStringList> serialList;

//    QString portName = vSerialInfo.at(0);
//    int baud = vSerialInfo.at(1).toInt();
//    int dataBit = vSerialInfo.at(2).toInt();
//    int Parity = vSerialInfo.at(3).toInt();
//    int stopBit = vSerialInfo.at(4).toInt();

//    qDebug() << "Iterator " << portName << baud << dataBit << Parity << stopBit; // 迭代器  ip port
//    UserSerialPort *serial = new UserSerialPort(mn,portName,baud,dataBit,Parity,stopBit);
//    serialList << (QStringList()<<version<<portName<<QString::number(baud));

//    //开始
//    connect(serial,SIGNAL(receiveMsg(QString,QString)),device,SLOT(socketReceiveMsgHandle(QString,QString)));
//    connect(serial,SIGNAL(sendMsg(QString,QString)),device,SLOT(socketSendMsgHandle(QString,QString)));
//    connect(device,SIGNAL(sendMsg(QString,QString)),serial,SLOT(sendMsgHandle(QString,QString)));

//    serial->setDevice(device->device());
//    serial->start();
//    m_vSerialCOM.append(serial);
//    mainLayout->addWidget(serial);

//    startDevice(mn,serialList);
}

UserClientHandle::~UserClientHandle()
{

}

void UserClientHandle::startClient()
{

}

//启动客户端
void UserClientHandle::startDevice(const QString &mn,const QList<QStringList> &serList)
{
    QStringList idList;
    for(int i=0;i<serList.count();i++) {
        QStringList server = serList.at(i);
        if(server.count()>=3) {
            idList.append(QString("%1<%2:%3>").arg(mn).arg(server.at(1)).arg(server.at(2)));
        }

        device->setChildIdentifirtList(idList);     //唯一标识列表
        device->initialization();
        device->start();                            //数采仪开始工作
    }
}

QString UserClientHandle::packBag(int cn, bool reply, bool split, bool updateQN)
{
    return device->packBag(cn,reply,split,updateQN);//选项、判断是否存在指令、0、1
}

void UserClientHandle::sendPackMsg(const QString &id, const QString &msg, bool reply, bool split)
{
    if(device->state()) {
        device->sendPackMsg(id,msg,reply,split);
    } else {
        QString mn = device->identifier();
        QMessageBox::information(this,tr("提示"),tr("数采仪(%1)未启动!").arg(mn));
    }
}

void UserClientHandle::sendPackMsg(const QString &msg, bool reply, bool split)
{
    if(device->state()) {
        device->sendPackMsg(msg,reply,split);
    } else {
        QString mn = device->identifier();
        QMessageBox::information(this,tr("提示"),tr("数采仪(%1)未启动!").arg(mn));
    }
}
//设置版本号
void UserClientHandle::setVersion(int ver)
{
    device->setVersion(ver);
}

