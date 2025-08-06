#include "userlogfile.h"
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QMutexLocker>

//删除客户端日志文件
void UserClientLogFile::removeLogFile(const QString &mn,const QString &ipaddr,int port,QString FileName)
{
    //删除日志文件
    QFile file(getPath(mn,ipaddr,port,FileName));
    if(file.exists()) {
        file.remove();
    }
}
//读客户端日志文件
QString UserClientLogFile::readLog(const QString &mn,const QString &ipaddr,int port,QString FileName)
{
    QString log;
    QFile file(getPath(mn,ipaddr,port,FileName));
    if(file.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream stream(&file);
        log = stream.readAll();
        file.close();
    }
    return log;
}
//写客户端日志文件
void UserClientLogFile::writeLog(const QString &mn,const QString &ipaddr,int port,const QString &log,QString FileName)
{
    QFile file(getPath(mn,ipaddr,port,FileName));
    if(file.open(QFile::Append | QFile::Text)) {
        QTextStream stream(&file);
        stream << QDATETIME << log << endl;
        file.close();
    }
}
//获取客户端存放路径
QString UserClientLogFile::getPath(const QString &mn,const QString &ipaddr,int port,QString FileName)
{
    QString path = toDirectoryPath(mn+ "/" + QString("%1(%2)").arg(ipaddr).arg(port) );
    //qDebug() << path;
    path = path + "/" + FileName;
    if(path.indexOf(".txt",0) == -1) {
        path.append(".txt");
    }
    return path;
}

//创建路径
QString UserClientLogFile::toDirectoryPath(const QString &path)
{
    QDir dir = QDir::current();
    if(!dir.exists(QDir::currentPath() + "/Log/clientLog/"+path)) {
        dir.mkpath(QDir::currentPath() + "/Log/clientLog/"+path);
    }
    dir.setPath(QDir::currentPath() + "/Log/clientLog/"+path);
    return dir.path();
}


//删除服务器日志文件
void UserServerLogFile::removeLogFile(const QString &mn,const QString &ipaddr,int port,QString FileName)
{
    //删除日志文件
    QFile file(getPath(mn,ipaddr,port,FileName));
    if(file.exists()) {
        file.remove();
    }
}
//读服务器日志文件
QString UserServerLogFile::readLog(const QString &mn,const QString &ipaddr,int port,QString FileName)
{
    QString log;
    QFile file(getPath(mn,ipaddr,port,FileName));
    if(file.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream stream(&file);
        log = stream.readAll();
        file.close();
    }
    return log;
}
//写服务器日志文件
void UserServerLogFile::writeLog(const QString &mn,const QString &ipaddr,int port,const QString &log,QString FileName)
{
    QFile file(getPath(mn,ipaddr,port,FileName));
    if(file.open(QFile::Append | QFile::Text)) {
        QTextStream stream(&file);
        stream << QDATETIME << log << endl;
        file.close();
    }
}
//获取服务器存放路径
QString UserServerLogFile::getPath(const QString &mn,const QString &ipaddr,int port,QString FileName)
{
    QString path = toDirectoryPath(mn+ "/" + QString("%1(%2)").arg(ipaddr).arg(port) );
    //qDebug() << path;
    path = path + "/" + FileName;
    if(path.indexOf(".txt",0) == -1) {
        path.append(".txt");
    }
    return path;
}

//创建路径
QString UserServerLogFile::toDirectoryPath(const QString &path)
{
    QDir dir = QDir::current();
    if(!dir.exists(QDir::currentPath() + "/Log/serverLog/"+path)) {
        dir.mkpath(QDir::currentPath() + "/Log/serverLog/"+path);
    }
    dir.setPath(QDir::currentPath() + "/Log/serverLog/"+path);
    return dir.path();
}
