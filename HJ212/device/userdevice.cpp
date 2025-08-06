#include "userdevice.h"
//#include "../source/files/userclientdatabasefile.h"
#include <QDebug>
//字段解析
QString fieldExtract(const QString &content,const QString &field,bool *ok)
{
    QString value;
    *ok = false;
    int length = field.length() + 1;
    int ps = content.indexOf(field+"=",0);
    int pe = content.indexOf(QRegExp("(;|,|&)"),ps+length);
    if((ps != -1) && (pe != -1)) {
        ps += length;
        value = content.mid(ps,pe-ps);
        *ok = true;
    }
    return value;
}
//bool needReplyCN(int cn)
//{
//    if(cn == 2011 || cn == 2031 || cn == 2051 || cn == 2061 || cn == 3020\
//            || cn == 1013 || cn == 1000 || cn == 1062 || cn == 1064 \
//            || cn == 2011 || cn == 2012 || cn == 2021 || cn == 2022)
//        return true;
//    else
//        return false;
//}
bool needReplyCN(int cn)
{
    if(cn == 2011 || cn == 2031 || cn == 2051 || cn == 2061 || cn == 3020\
            || cn == 1012 || cn == 1013 || cn == 1000 || cn == 1011 || cn == 1061 || cn == 1063 || cn == 1062 || cn == 1064 \
            || cn == 2011 || cn == 2012 || cn == 2021 || cn == 2022)
        return true;
    else
        return false;
}
//帧检测
QString getCP(const QString &buffer)
{
    int ps = buffer.indexOf("CP=&&",0);
    int pe = buffer.indexOf("&&",ps+5);
    if((ps != -1) && (pe != -1)) {
        pe += 2;
        return buffer.mid(ps,pe-ps);
    }
    return "";
}

UserDevice::UserDevice(enum Direction dir,QObject *parent) : QObject(parent)
{
    DeviceDir = dir;        //{Upper=0,Lower=1};  0服务器  1客户端
    DeviceState = false;

    DeviceMN = "00000000000152316J000000";
    DevicePW = "100000";
    DeviceST = "32";
    Version = 1;            //0 HJ-2005  1HJ-2016
    OverTime = 21;
    ReCount = 22;
    RealCycle = 23;
    MinCycle = 24;
    RealUpload = true;
    MinUpload = true;
    HourUpload = true;
    PollutionControlUpload = false;
    Request = 0;
    Result = 0;
    connect(&DataManager,SIGNAL(timeout()),this,SLOT(onTimeDataManager()));
    DataManager.start(1000);
}

UserDevice::UserDevice(enum Direction dir,const QString &mn,const QString &pw,const QString &st,int version,QObject *parent) : QObject(parent)
{
    DeviceDir = dir;
    DeviceState = false;

    DeviceMN = mn;
    DevicePW = pw;
    DeviceST = st;
    Version = version;
    OverTime = 25;
    ReCount = 26;
    RealCycle = 27;
    MinCycle = 28;
    RealUpload = true;
    MinUpload = true;
    HourUpload = true;
    PollutionControlUpload = false;
    Request = 0;
    Result = 0;
    PollutantList.append(new UserPollutant("a21026","二氧化硫",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21002","氮氧化物",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21026","二氧化硫",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21002","氮氧化物",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21026","二氧化硫",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21002","氮氧化物",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21026","二氧化硫",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21002","氮氧化物",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21026","二氧化硫",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21002","氮氧化物",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21026","二氧化硫",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21002","氮氧化物",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21026","二氧化硫",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21002","氮氧化物",1,"ug/m3",1));
    PollutantList.append(new UserPollutant("a21002","氮氧化物",1,"ug/m3",1));
    //connect(&DataManager,SIGNAL(timeout()),this,SLOT(onTimeDataManager()));
    //DataManager.start(1000);
}

UserDevice::~UserDevice()
{
    DeviceState = false;
    qDeleteAll(PollutantList.begin(),PollutantList.end());        //先对所有成员调用delete
    PollutantList.clear();                                        //再清空列表
    qDeleteAll(ManageList.begin(),ManageList.end());
    ManageList.clear();
}

//
void UserDevice::initialization(const QString &mn)
{
    //    if(DeviceDir==Lower) {
    //        //初始化监测点数采仪
    //        QStringList config = UserClientDatabaseFile::PollutantList(mn);

    //        //初始化污染监测因子
    //        QList<QStringList> pollutantList = UserClientDatabaseFile::pollutantConfigList(mn);
    //        for(int i=0;i<pollutantList.count();i++) {
    //            QStringList pollutant = pollutantList.at(i);
    //            if(pollutant.count()>=5) {
    //                QString code = pollutant.at(0);
    //                QString name = pollutant.at(1);
    //                int type = pollutant.at(2).toInt();
    //                QString dUnit = pollutant.at(3);
    //                int dDot = pollutant.at(4).toInt();
    //                if(type>=3 && pollutant.count()>=7) {
    //                    QString qUnit = pollutant.at(5);
    //                    int qDot = pollutant.at(6).toInt();
    //                    PollutantList.append(new UserPollutant(code,name,type,dUnit,dDot,qUnit,qDot));
    //                } else {
    //                    PollutantList.append(new UserPollutant(code,name,type,dUnit,dDot));
    //                }
    //            }
    //        }
    //        //初始化污染治理设施
    //    }
    //UserPollutant(const QString &code,const QString &name,int type,const QString &dUnit,int dDot,const QString &qUnit,int qDot,QObject *parent=0);

}
//数采仪开机
void UserDevice::start()
{
    DeviceState = true;
}
//数采仪关机
void UserDevice::stop()
{
    DeviceState = false;
}
//数采仪状态
bool UserDevice::state()
{
    return DeviceState;
}

//数采仪接收消息
void UserDevice::receiveMessage(const QString &msg)
{
    if(DeviceDir==Upper) {
        emit protocolUnpack(msg);       //命令解包 获取result
        qDebug() << "服务器解包： Request" << Request << "Result" << Result << "Command" << Command;

        //请求指令执行
        //qDebug() << __FUNCTION__ << Command << Result;
        if(Result==1) {
            if(Request == 1) {    //判断是否需要回应请求
                bool PNUMOk;
                bool PNOOk;
                bool FlagOk;
                QString PNUM = fieldExtract(msg,"PNUM",&PNUMOk);
                QString PNO = fieldExtract(msg,"PNO",&PNOOk);
                int    Flag = getbit(fieldExtract(msg,"Flag",&FlagOk).toInt(),0);
                if((!PNUMOk && !PNOOk) || (PNUM == PNO  && PNUMOk && PNOOk  ))
                {
                    //if(FlagOk && Flag == 1)
                    //{
                        QString frame;
                        if(Command == 1013 || Command == 2012 || Command == 2022)
                            DevicePackAndSend("",&frame,9013,false,false);     //回复应答ST=91 CN=9014
                        else
                            DevicePackAndSend("",&frame,9014,false,false);     //回复应答ST=91 CN=9014
                    //}
                }
            }
            if(ReceiveCommandHandle()) {    //判断是否需要回应请求
                QString frame;
                DevicePackAndSend("",&frame,Command,needReplyCN(Command),false);
            }
        } else {
            emit runningLog(QString("接收帧错误，ErrorCode=%1").arg(Result));
        }
    }
}
//数采仪接收消息
void UserDevice::receiveMessage(const QString &id,const QString &msg)
{
    if(DeviceDir==Lower) {
        emit protocolUnpack(msg);   //解析数据帧
        //不需要回复服务器的应答信号
        if(Command == 9014)
            return;
        qDebug() << "客户端解包： Request" << Request << "Result" << Result << "Command" << Command;

        //发送请求响应
        if(Request>0 || (Version == 0 && (Command == 2012 || Command == 2022))) {
            QString frame;
            if(Command == 1013 || Command == 2012 || Command == 2022)
                emit DevicePackAndSend(id,&frame,9013,false,false);     //回复应答ST=91 CN=9014
            else
                emit DevicePackAndSend(id,&frame,9011,false,false);
        }
        //请求指令执行
        if(Result==0) {
            if(ReceiveCommandHandle()) {
                QString frame;
                emit DevicePackAndSend(id,&frame,Command,false,false);      //目前默认回复的数据 需要应答
            }
        }
        //发送执行结果
        if(Result == 1) {
            QString frame;
            emit DevicePackAndSend(id,&frame,9012,false,false);
        }
    }
}

//接收指令执行
bool UserDevice::ReceiveCommandHandle()
{
    bool ok = false;
    //ok 表示是否需要根据命令号回复信息  Result判断是否要回复2012
    if(DeviceDir==Upper) {
        switch(Command) {
        case 1011 : /* ok = timeSetAndQueryUnpack(content); */ break;
        case 1013 : /* ok = emptyContentUnpack(content); */ break;
        case 1061 : /* ok = realCycleSetAndQueryUnpack(content); */ break;
        case 1063 : /* ok = minCycleSetAndQueryUnpack(content); */ break;
        case 2011 : /* ok = realDataUploadUnpack(content); */ break;
        case 2021 : /* ok = manageFacilityStatusUploadUnpack(content); */ break;
        case 2031 : /* ok = dayDataUploadUnpack(content); */ break;
        case 2041 : /* ok = manageFacilityTimeUploadUnpack(content); */ break;
        case 2051 : /* ok = minuteDataUploadUnpack(content); */ break;
        case 2061 : /* ok = hourDataUploadUnpack(content); */ break;
        case 2081 : /* ok = restartTimeUploadUnpack(content); */ break;
        case 3019 : /* ok = analyzerSamplingCycleUnpack(content); */ break;
        case 3020 : /* ok = analyzerSamplingStopTimeRespondUnpack(content); */ break;
        case 3021 : /* ok = analyzerIdentifierUploadUnpack(content); */ break;
        case 3022 : /* ok = informationUploadUnpack(content); */ break;
        case 9011 : /* ok = requestRespondUnpack(content); */ break;
        case 9012 : /* ok = resultRespondUnpack(content); */ break;
        }
    } else if(DeviceDir==Lower) {
        switch(Command) {   //需要执行command的指令 ok = false  执行回复对应指令 ok = true
        case 1000 : /* overTimeAndReCountSetUnpack(content); */Result = 1; ok = false; break;
        case 1011 : /* emptyContentUnpack(content); */ Result = 1; ok = true; break;
        case 1012 : /* timeSetAndQueryUnpack(content); */ break;
        case 1013 : /* timeCalibrationRespondUnpack(content); */ break;
        case 1061 : /* emptyContentUnpack(content); */ Result = 1; ok = true; break;
        case 1062 : /* realCycleSetAndQueryUnpack(content); */ break;
        case 1063 : /* emptyContentUnpack(content); */ Result = 1; ok = true; break;
        case 1064 : /* minCycleSetAndQueryUnpack(content); */ break;
        case 1072 : /* passwordSetUnpack(content); */ break;
        case 2011 : /* emptyContentUnpack(content); */ if(Version == 0){Result = 0; ok = true;} else {Result = 1; ok = false;} break;
        case 2012 : /* emptyContentUnpack(content); */ Result = 0; ok = false; break;
        case 2021 : /* emptyContentUnpack(content); */ if(Version == 0){Result = 0; ok = true;} else {Result = 1; ok = false;} break;
        case 2022 : /* emptyContentUnpack(content); */ break;
        case 2031 : /* historyRequestUnpack(content); */ Result = 1; ok = true; break;
        case 2041 : /* historyRequestUnpack(content); */ break;
        case 2051 : /* historyRequestUnpack(content); */ Result = 1; ok = true; break;
        case 2061 : /* historyRequestUnpack(content); */ Result = 1; ok = true; break;
        case 3011 : /* analyzerRequestUnpack(content); */ break;
        case 3012 : /* analyzerRequestUnpack(content); */ break;
        case 3013 : /* analyzerRequestUnpack(content); */ break;
        case 3014 : /* analyzerRequestUnpack(content); */ break;
        case 3015 : /* analyzerRequestUnpack(content); */ break;
        case 3016 : /* analyzerRequestUnpack(content); */ break;
        case 3017 : /* analyzerTimeCalibrationRequestUnpack(content); */ break;
        case 3018 : /* analyzerSamplingCycleUnpack(content); */ break;
        case 3019 : /* analyzerRequestUnpack(content); */ break;
        case 3020 : /* analyzerRequestUnpack(content); */ Result = 1; ok = true;break;
        case 3021 : /* analyzerRequestUnpack(content); */ break;
        case 3022 : /* informationRequestUnpack(content); */ break;
        case 9013 : /* emptyContentUnpack(content); */ break;
        case 9014 : /* emptyContentUnpack(content); */ break;
        }
    }
    return ok;
}
