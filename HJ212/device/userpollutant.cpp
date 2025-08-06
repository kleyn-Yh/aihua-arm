#include "userpollutant.h"
#include <QDebug>
UserPollutant::UserPollutant(const QString &code,const QString &name,int type,const QString &dUnit,int dDot,const QString &qUnit,int qDot,QObject *parent) : QObject(parent)
{
    setPollutantParameter(code,name,type,dUnit,dDot,qUnit,qDot);
}
UserPollutant::UserPollutant(const QString &code,const QString &name,int type,const QString &dUnit,int dDot,QObject *parent) : QObject(parent)
{
    setPollutantParameter(code,name,type,dUnit,dDot);
}

UserPollutant::~UserPollutant()
{

}

void UserPollutant::setPollutantParameter(const QString &code,const QString &name,int type,const QString &dUnit,int dDot,const QString &qUnit,int qDot)
{
    Parameter.Code = code;
    Parameter.Name = name;
    Parameter.Type = type;
    Parameter.DensityUnit = dUnit;
    Parameter.DensityDot = dDot;
    Parameter.QuantityUnit = qUnit;
    Parameter.QuantityDot = qDot;
}

void UserPollutant::setPollutantParameter(const QString &code,const QString &name,int type,const QString &dUnit,int dDot)
{
    Parameter.Code = code;
    Parameter.Name = name;
    Parameter.Type = type;
    Parameter.DensityUnit = dUnit;
    Parameter.DensityDot = dDot;
}

float UserPollutant::couData(enum TimmingType type)
{
    float data = -1;
    if(type==MINUTE)
    {
        data = MinuteData.Cou;
    } else if(type==HOUR) {
        data = HourData.Cou;
    } else if(type==DAY) {
        data = DayData.Cou;
    } else if(type==WEEK) {
        data = WeekData.Cou;
    } else if(type==MOUTH) {
        data = MouthData.Cou;
    }
    return data;
}

float UserPollutant::minData(enum TimmingType type)
{
    float data = -1;
    if(type==MINUTE)
    {
        data = MinuteData.Min;
    } else if(type==HOUR) {
        data = HourData.Min;
    } else if(type==DAY) {
        data = DayData.Min;
    } else if(type==WEEK) {
        data = WeekData.Min;
    } else if(type==MOUTH) {
        data = MouthData.Min;
    }
    return data;
}

float UserPollutant::avgData(enum TimmingType type)
{
    float data = -1;
    if(type==MINUTE)
    {
        data = MinuteData.Avg;
    } else if(type==HOUR) {
        data = HourData.Avg;
    } else if(type==DAY) {
        data = DayData.Avg;
    } else if(type==WEEK) {
        data = WeekData.Avg;
    } else if(type==MOUTH) {
        data = MouthData.Avg;
    }
    return data;
}

float UserPollutant::maxData(enum TimmingType type)
{
    float data = -1;
    if(type==MINUTE)
    {
        data = MinuteData.Max;
    } else if(type==HOUR) {
        data = HourData.Max;
    } else if(type==DAY) {
        data = DayData.Max;
    } else if(type==WEEK) {
        data = WeekData.Max;
    } else if(type==MOUTH) {
        data = MouthData.Max;
    }
    return data;
}

float UserPollutant::zsMinData(enum TimmingType type)
{
    float data = -1;
    if(type==MINUTE)
    {
        data = MinuteData.ZsMin;
    } else if(type==HOUR) {
        data = HourData.ZsMin;
    } else if(type==DAY) {
        data = DayData.ZsMin;
    } else if(type==WEEK) {
        data = WeekData.ZsMin;
    } else if(type==MOUTH) {
        data = MouthData.ZsMin;
    }
    return data;
}

float UserPollutant::zsAvgData(enum TimmingType type)
{
    float data = -1;
    if(type==MINUTE){
        data = MinuteData.ZsAvg;
    } else if(type==HOUR) {
        data = HourData.ZsAvg;
    } else if(type==DAY) {
        data = DayData.ZsAvg;
    } else if(type==WEEK) {
        data = WeekData.ZsAvg;
    } else if(type==MOUTH) {
        data = MouthData.ZsAvg;
    }
    return data;
}

float UserPollutant::zsMaxData(enum TimmingType type)
{
    float data = -1;
    if(type==MINUTE)
    {
        data = MinuteData.ZsMax;
    } else if(type==HOUR) {
        data = HourData.ZsMax;
    } else if(type==DAY) {
        data = DayData.ZsMax;
    } else if(type==WEEK) {
        data = WeekData.ZsMax;
    } else if(type==MOUTH) {
        data = MouthData.ZsMax;
    }
    return data;
}

char UserPollutant::timmingFlag(enum TimmingType type)
{
    char flag = 'F';
    if(type==MINUTE)
    {
        flag = MinuteData.Flag;
    } else if(type==HOUR) {
        flag = HourData.Flag;
    } else if(type==DAY) {
        flag = DayData.Flag;
    } else if(type==WEEK) {
        flag = WeekData.Flag;
    } else if(type==MOUTH) {
        flag = MouthData.Flag;
    }
    return flag;
}

void UserPollutant::updateRealData()      //更新污染监测因子实时数据
{
    //后续从数据库获取
    RealData.SamplingTime = QDateTime::currentDateTime();
}
void UserPollutant::updateMinuteData()    //更新污染监测因子分钟数据
{

}
void UserPollutant::updateHourData()      //更新污染监测因子小时数据
{

}
void UserPollutant::updateDayData()       //更新污染监测因子日数据
{

}
void UserPollutant::updateWeekData()      //更新污染监测因子周数据
{

}
void UserPollutant::updateMouthData()     //更新污染监测因子月数据
{

}
void UserPollutant::updateAllData()       //更新所有数据
{

}
