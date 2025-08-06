#ifndef USERCLIENTLOGFILE_H
#define USERCLIENTLOGFILE_H

#include <QDateTime>
#include <QObject>
#include <QString>
#define QDATE qPrintable(QDate::currentDate().toString("yyyy-MM-dd"))
#define QDATETIME qPrintable(QDateTime::currentDateTime().toString("yyyy_MM_dd_hh_mm_ss  "))


class UserClientLogFile
{

public:
    UserClientLogFile(){}
    static void removeLogFile(const QString &mn,const QString &ipaddr,int port,QString FileName);
    static QString readLog(const QString &mn,const QString &ipaddr,int port,QString FileName);
    static void writeLog(const QString &mn,const QString &ipaddr,int port,const QString &log,QString FileName = QDATE);
    static QString getPath(const QString &mn,const QString &ipaddr,int port,QString FileName);
    static  QString toDirectoryPath(const QString &path);
};

class UserServerLogFile
{

public:
    UserServerLogFile(){}
    static void removeLogFile(const QString &mn,const QString &ipaddr,int port,QString FileName);
    static QString readLog(const QString &mn,const QString &ipaddr,int port,QString FileName);
    static void writeLog(const QString &mn,const QString &ipaddr,int port,const QString &log,QString FileName = QDATE);
    static QString getPath(const QString &mn,const QString &ipaddr,int port,QString FileName);
    static QString toDirectoryPath(const QString &path);
};

#endif // USERCLIENTLOGFILE_H
