#ifndef USERPROTOCOL_H
#define USERPROTOCOL_H

#include "userframe.h"

class UserProtocol : public UserFrame
{
    Q_OBJECT
public:
    explicit UserProtocol(enum Direction dir,QObject *parent=0);
    explicit UserProtocol(enum Direction dir,const QString &mn,const QString &pw,const QString &st,int version,QObject *parent=0);
    ~UserProtocol();
    int protocolUnpack(const QString &buffer);
    QString protocolPack(int cn);
    QString protocolPack(int cn,bool reply,bool split);
public slots:
    void protocolUpdateQNHandle();
    void protocolUnpackHandle(const QString &buffer);
    void protocolPackHandle(QString *frame,int cn,bool reply,bool split);   //CN--->cn命令号  FLAG--->reply应答标志位 拆分标志位
    void protocolPackHandleWidthPUMPPNO(QString *frame,QString CP,int cn,bool reply,bool split,int num, int no);   //CN--->cn命令号  FLAG--->reply应答标志位 拆分标志位

private:
    QString Frame;
};

#endif // USERPROTOCOL_H
