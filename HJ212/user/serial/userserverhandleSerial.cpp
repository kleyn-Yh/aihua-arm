#include "UserServerHandleSerial.h"

#include <QMessageBox>
#include <QGridLayout>
#include <QPalette>
#include <QMessageBox>
//构造函数
UserServerHandleSerial::UserServerHandleSerial(QStringList baseInfo,QStringList vSerialInfo,QString version,QWidget *parent) : QWidget(parent)
{
    HJVersion = version.toInt();
    mainLayout = new QGridLayout(this);
    mainLayout->setSpacing(12);
    mainLayout->setMargin(4);
    //创建服务器
    m_server = new UserServerDeviceLinkSerial(baseInfo,vSerialInfo);
    m_server->setVersion(HJVersion);    //设置版本
    m_server->initialization();
    //m_server->start();
    mainLayout->addWidget(m_server);
}
UserServerHandleSerial::~UserServerHandleSerial()
{

}
//启用服务器
void UserServerHandleSerial::startServer(const QStringList &mnList)
{
    if(m_server != nullptr) {
        m_server->start();
    }
}
//停止服务器
void UserServerHandleSerial::stopServer()
{
    if(m_server != nullptr) {
        m_server->stop();
    }
}
//删除服务器
void UserServerHandleSerial::deleteServer()
{
    if(m_server != nullptr) {
        delete m_server;
    }
}
//设置通讯版本
void UserServerHandleSerial::setVersion(int ver)
{
    m_server->setVersion(ver);
}
//组包
QString UserServerHandleSerial::packBag(int cn, bool reply, bool split, bool updateQN)
{
    return m_server->packBag(cn,reply,split,updateQN);
}
//发送数据包
bool UserServerHandleSerial::sendBag(QString BagData)
{
    if(m_server!=nullptr) {
        if(m_server->state()) {
            m_server->sendMessage(BagData);
            return true;
        } else {
            QMessageBox::information(this,tr("提示"),tr("监测点(%1)未连接!").arg(m_server->identifier()));
            return false;
        }
    } else {
        QMessageBox::information(this,tr("提示"),tr("请选择一个监测点进行帧发送!"));
        return false;
    }
}
