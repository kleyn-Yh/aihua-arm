#ifndef USERPOLLUTANT_H
#define USERPOLLUTANT_H

#include <QObject>
#include <QDateTime>
#include <QTimer>

/*污染监测因子参数类型定义 */
struct PollParaType
{
    QString Code; //污染监测因子编码
    QString Name; //污染监测因子名称
    int Type;     //污染监测因子类型
    QString DensityUnit; //浓度单位
    int DensityDot; //浓度精度
    QString QuantityUnit; //累计值单位
    int QuantityDot; //累计值精度
    void Empty()
    {
        Type = 1;
        DensityDot = 1;
        QuantityDot = 1;
    }

    PollParaType()
    {Empty();}
};
/*实时数据类型定义 */
struct PollRealDataType
{
    double Rtd;              //实时采样数据
    double ZsRtd;            //采样折算数据
    char Flag;              //监测仪器数据标记
    char SamplingFlag;
    QDateTime SamplingTime; //采样时间
    void Empty()
    {
        Rtd = 0;
        ZsRtd = 0;
        Flag = 'N';
        SamplingTime = QDateTime::currentDateTime();
    }

    PollRealDataType()
    {Empty();}
};
/*分钟、小时、日数据类型定义 */
struct PollTimmingDataType
{
    double Cou;      //污染物指定时间内累计值
    double Avg;      //污染物指定时间内平均值
    double Min;      //污染物指定时间内最小值
    double Max;      //污染物指定时间内最大值
    double ZsAvg;    //污染物实时采样折算数据
    double ZsMin;    //污染物指定时间内最小折算值
    double ZsMax;    //污染物指定时间内最大折算值
    char  Flag;      //监测仪器数据标记
    QDateTime SamplingTime; //采样时间
    void Empty()
    {
        Cou = 0;      //污染物指定时间内累计值
        Avg = 0;      //污染物指定时间内平均值
        Min = 0;      //污染物指定时间内最小值
        Max = 0;      //污染物指定时间内最大值
        ZsAvg = 0;    //污染物实时采样折算数据
        ZsMin = 0;    //污染物指定时间内最小折算值
        ZsMax = 0;    //污染物指定时间内最大折算值
        Flag = 'N';      //监测仪器数据标记
        SamplingTime = QDateTime::currentDateTime();
    }

    PollTimmingDataType()
    {Empty();}
};

class UserPollutant : public QObject
{
    Q_OBJECT
public:
    enum TimmingType {MINUTE=0,HOUR=1,DAY=2,WEEK=3,MOUTH=4};
    explicit UserPollutant(const QString &code,const QString &name,int type,const QString &dUnit,int dDot,const QString &qUnit,int qDot,QObject *parent=0);
    explicit UserPollutant(const QString &code,const QString &name,int type,const QString &dUnit,int dDot,QObject *parent=0);
    ~UserPollutant();
    QString code() {return Parameter.Code;}
    QString name() {return Parameter.Name;}
    int type() {return Parameter.Type;}
    QString densityUnit() {return Parameter.DensityUnit;}
    int densityDot() {return Parameter.DensityDot;}
    QString quantityUnit() {return Parameter.QuantityUnit;}
    int quantityDot() {return Parameter.QuantityDot;}
    void setPollutantParameter(const QString &code,const QString &name,int type,const QString &dUnit,int dDot,const QString &qUnit,int qDot);
    void setPollutantParameter(const QString &code,const QString &name,int type,const QString &dUnit,int dDot);

    float realData() {return RealData.Rtd;}
    float zsRealData() {return RealData.ZsRtd;}
    char realFlag() {return RealData.Flag;}

    void updateRealData();      //更新污染监测因子实时数据
    void updateMinuteData();    //更新污染监测因子分钟数据
    void updateHourData();      //更新污染监测因子小时数据
    void updateDayData();       //更新污染监测因子日数据
    void updateWeekData();      //更新污染监测因子周数据
    void updateMouthData();     //更新污染监测因子月数据
    void updateAllData();       //更新所有数据

    float couData(enum TimmingType type);
    float minData(enum TimmingType type);
    float avgData(enum TimmingType type);
    float maxData(enum TimmingType type);
    float zsMinData(enum TimmingType type);
    float zsAvgData(enum TimmingType type);
    float zsMaxData(enum TimmingType type);
    char timmingFlag(enum TimmingType type);

    QDateTime realDataTime() {return RealData.SamplingTime;}
    QDateTime minuteDataTime() {return MinuteData.SamplingTime;}
    QDateTime hourDataTime() {return HourData.SamplingTime;}
    QDateTime dayDataTime() {return DayData.SamplingTime;}
    QDateTime weekDataTime() {return WeekData.SamplingTime;}
    QDateTime mouthDataTime() {return MouthData.SamplingTime;}

    PollParaType getParameter() {return Parameter;}         //污染监测因子参数
    PollRealDataType getRealData() {return RealData;}       //污染监测因子实时数据
    PollTimmingDataType getMinuteData() {return MinuteData;}  //污染监测因子分钟数据
    PollTimmingDataType getHourData() {return HourData;}    //污染监测因子小时数据
    PollTimmingDataType getDayData() {return DayData;}     //污染监测因子日数据
    PollTimmingDataType getWeekData() {return WeekData;}    //污染监测因子周数据
    PollTimmingDataType getMouthData() {return MouthData;}   //污染监测因子月数据
private:
    PollParaType Parameter;         //污染监测因子参数
    PollRealDataType RealData;      //污染监测因子实时数据
    PollTimmingDataType MinuteData; //污染监测因子分钟数据
    PollTimmingDataType HourData;   //污染监测因子小时数据
    PollTimmingDataType DayData;    //污染监测因子日数据
    PollTimmingDataType WeekData;   //污染监测因子周数据
    PollTimmingDataType MouthData;  //污染监测因子月数据
};

#endif // USERPOLLUTANT_H
