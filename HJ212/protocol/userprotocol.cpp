#include "userprotocol.h"

UserProtocol::UserProtocol(enum Direction dir,QObject *parent) : UserFrame(dir,parent)
{

}

UserProtocol::UserProtocol(enum Direction dir,const QString &mn,const QString &pw,const QString &st,int version,QObject *parent)
    : UserFrame (dir,mn,pw,st,version,parent)
{

}

UserProtocol::~UserProtocol()
{

}

//HJ/T212标准解包
int UserProtocol::protocolUnpack(const QString &buffer)
{
    bool ok;
    Frame.clear();
    Frame = frameCheck(buffer,ok);
    if(ok) {
        if(frameUnpack(Frame)) {
            if(packetUnpack(framePacket())) {           //get QnRtn
                if(contentUnpack(packetCP(),packetCN())) {  //get exeRtn
                    ok = true;
                }
            }
        }
    }
    if(ok) {
        return packetCN();
    } else {
        return -1;
    }
}
//HJ/T212标准打包
QString UserProtocol::protocolPack(int cn)
{
    setPacketCP(contentPack(cn));
    setPacketCN(cn);
    setReplyAndSplit(needReplyCN(cn),false);      //Flag 是否应答,是否拆包设置
    setFramePacket(packetPack());
    return framePack();
}
//更新QN
void UserProtocol::protocolUpdateQNHandle()
{
    setPacketQN();
}
//HJ/T212标准解包槽函数
void UserProtocol::protocolUnpackHandle(const QString &buffer)
{
    int cn = protocolUnpack(buffer);
    if(device()!=NULL) {
        device()->setCommand(cn);
        device()->setResult(result());
        device()->setRequest(request());
    }
}
//HJ/T212标准打包槽函数
void UserProtocol::protocolPackHandle(QString *frame,int cn,bool reply,bool split)
{
    *frame = protocolPack(cn,reply,split);
}
//打包不分包数据
QString UserProtocol::protocolPack(int cn,bool reply,bool split)
{
    setPacketCP(contentPack(cn));       //报文内容设置
    setPacketCN(cn);                    //设置命令号
    setReplyAndSplit(reply,split);      //Flag 是否应答,是否拆包设置
    setFramePacket(packetPack());       //报文打包
    return framePack();
}
//打包分包数据
void UserProtocol::protocolPackHandleWidthPUMPPNO(QString *frame, QString CP, int cn, bool reply, bool split, int num, int no)
{
    setPacketPNUM(num);
    setPacketPNO(no);
    setPacketCP(CP);                    //报文内容设置
    setPacketCN(cn);                    //设置命令号
    setReplyAndSplit(reply,split);      //Flag 是否应答,是否拆包设置
    setFramePacket(packetPack());       //报文打包
    *frame = framePack();
}









