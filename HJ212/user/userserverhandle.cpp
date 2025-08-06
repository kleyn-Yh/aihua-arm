#include "userserverhandle.h"

#include <QMessageBox>
#include <QGridLayout>
#include <QPalette>
#include <QMessageBox>
//构造函数
UserServerHandle::UserServerHandle(QString ip,int port,QString version,QWidget *parent) : QWidget(parent)
{
    HJVersion = version.toInt();
    mainLayout = new QGridLayout(this);
    mainLayout->setSpacing(12);
    mainLayout->setMargin(4);
    createServer(ip,port); //创建服务器
}

UserServerHandle::~UserServerHandle()
{

}

//创建服务器
void UserServerHandle::createServer(const QString &ipaddr,int port)
{
    if(m_server == nullptr) {
        m_server = new UserServerListen(ipaddr,port);
        connect(m_server,SIGNAL(connection(QString,UserTcpSocket*)), \
                this,SLOT(listenConnectedHandle(QString,UserTcpSocket*)));
        //mainLayout->addWidget(m_server);
    }
}
//启用服务器
void UserServerHandle::startServer(const QStringList &mnList)
{
    if(m_server != nullptr) {
        m_server->setChildIdentifirtList(mnList);
        m_server->start();
    }
}
//停止服务器
void UserServerHandle::stopServer()
{
    if(m_server != nullptr) {
        m_server->stop();
    }
}
//删除服务器
void UserServerHandle::deleteServer()
{
    if(m_server != nullptr) {
        delete m_server;
    }
}
//查找服务器监测点
int UserServerHandle::findDevice(const QString &ipaddr,int port,const QString &mn)
{
    int index = -1;
    QString id = QString("%1:%2<%3>").arg(ipaddr).arg(port).arg(mn);
    for(int i=0;i<m_vDevice.count();i++) {
        if(m_vDevice.at(i)->identifier()==id) {
            index = i;
            break;
        }
    }
    return index;
}
//创建服务器监测点
void UserServerHandle::createDevice(const QString &ipaddr,int port,const QStringList &baseInfo)
{
    if(baseInfo.count()>=4) {
        if(m_server != nullptr && findDevice(ipaddr,port,baseInfo.at(1))==-1) {
            UserServerDeviceLink *device = new UserServerDeviceLink(ipaddr,port,baseInfo);
            device->setVersion(HJVersion);    //设置版本
            m_vDevice.append(device);
            mainLayout->addWidget(device);
        }
    }
}
//启动服务器监测点
void UserServerHandle::connectDevice(const QString &ipaddr,int port,const QString &mn,UserTcpSocket *socket)
{
    int deviceIndex = findDevice(ipaddr,port,mn);
    if(m_server != nullptr && deviceIndex!=-1) {
        m_vDevice.at(deviceIndex)->initialization();
        m_vDevice.at(deviceIndex)->start(socket);
    }
}
//停止服务器监测点
void UserServerHandle::disconnectDevice(const QString &ipaddr,int port,const QString &mn)
{
    int index = findDevice(ipaddr,port,mn);
    if(index!=-1) {
        m_vDevice.at(index)->stop();
    }
}
//删除服务器监测点
void UserServerHandle::deleteDevice(const QString &ipaddr,int port,const QString &mn)
{
    int index = findDevice(ipaddr,port,mn);
    if(index!=-1) {
        delete m_vDevice.at(index);
        m_vDevice.removeAt(index);
    }
}
//创建服务器所有监测点
void UserServerHandle::createServerAllDevice(const QString &ipaddr,int port,const QList<QStringList> &baseInfoList)
{
    for(int i=0;i<baseInfoList.count();i++) {
        createDevice(ipaddr,port,baseInfoList.at(i));
    }
}
//删除服务器所有监测点
void UserServerHandle::deleteServerAllDevice(const QString &ipaddr,int port)
{
    QString id = QString("%1:%2<").arg(ipaddr).arg(port);
    for(int i=0;i<m_vDevice.count();i++) {
        if(m_vDevice.at(i)->identifier().indexOf(id,0)!=-1) {
            m_vDevice.at(i)->stop();
            delete m_vDevice.at(i);
            m_vDevice.removeAt(i);
        }
    }
}
//设置通讯版本
void UserServerHandle::setVersion(int ver)
{
    for(int i=0;i<m_vDevice.count();i++) {
        m_vDevice.at(i)->setVersion(ver);
    }
}
//识别到一个服务器监测设备链接建立槽函数
void UserServerHandle::listenConnectedHandle(const QString &id,UserTcpSocket *socket)
{
    int ps = id.indexOf(':',0);
    int pd = id.indexOf('<',0);
    int pe = id.indexOf('>',0);
    if(ps!=-1 && pd!=-1 && pe !=-1) {
        QString ipaddr = id.left(ps);
        int port = id.mid(ps+1,pd-ps-1).toInt();
        QString mn = id.mid(pd+1,pe-pd-1);
        connectDevice(ipaddr,port,mn,socket);
    }
}

//组包
QString UserServerHandle::packBag(int cn, bool reply, bool split, bool updateQN)
{
    UserServerDeviceLink *currentDevice = m_vDevice.at(currentServerIndex);
    return currentDevice->packBag(cn,reply,split,updateQN);
}
//发送数据包
bool UserServerHandle::sendBag(QString BagData)
{
    UserServerDeviceLink *currentDevice = m_vDevice.at(currentServerIndex);
    QString id = currentDevice->identifier();
    if(currentDevice!=nullptr) {
        if(currentDevice->state()) {
            currentDevice->sendMessage(BagData);
            return true;
        } else {
            QMessageBox::information(this,tr("提示"),tr("监测点(%1)未连接!").arg(currentDevice->identifier()));
            return false;
        }
    } else {
        QMessageBox::information(this,tr("提示"),tr("请选择一个监测点进行帧发送!"));
        return false;
    }
}
