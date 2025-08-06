#ifndef PARMSQL_H
#define PARMSQL_H

#include "QString"

#include <QSqlDatabase>     //可以用来连接和打开数据库
#include <QSqlQuery>        //可以用来真正访问操作数据库
#include <QSqlError>
#include <QDateTime>
#include <QLocale>

#include <QDir>


enum HISTORY_TYPE {
    NoError = 0,
    HISTORY_REAL,
    HISTORY_MIN,
    HISTORY_HOUR,
    HISTORY_DAY,
    HISTORY_OCTAVE1,
    HISTORY_OCTAVE3,
    HISTORY_WEATHER
};
//===========================================爱华声级器参数、数据=================================//
//统计数据
typedef struct
{
    QString nTimeStep;          //时间
    float L5;
    float L10;
    float L50;
    float L90;
    float L95;
    float Leq;
    float SD;
    float Lmax;
    float Lmin;
    float SEL;
    float Ldmax;
    float Ldmin;
    float Lnmax;
    float Lnmin;
    float Ld;
    float Ldn;
    float Ln;
} AIHUA_DATA;

typedef struct
{
    QString nTimeStep;          //时间
    float LAF;
    float LAS;
    float LAI;
    float LCF;
    float LCS;
    float LCI;
    float LZF;
    float LZS;
    float LZI;
    float LAeq1s;
    float LCeq1s;
    float LZeq1s;
} AIHUA_DATA_REAL;

typedef struct
{
    QString nTimeStep;          //时间
    float dataHz_3[37];
    float dataHz_1[12];
    float dataAcz[3];
} AIHUA_DATA_OCTAVE;

//参数配置信息
typedef struct
{
    QString integral_mode;

    int real_id;
    int history_day_id;
    int history_hour_id;
    int history_min_id;
    int history_octave1_id;
    int history_octave3_id;
    int history_weather_id;

} HISTORY_CONFIG;

//===========================================声纹识别参数、数据=================================//
typedef struct
{
    /* 当前触发声音类型 1：雨，2：风，3：雷，4：鸟，5：蛙，6：狗，7：虫，8：其他，9：自然气象，10：自然混合，
     * 11：动物鸣叫，12：鸣笛声，13：气动声，14：引擎声，15：钻孔声，16：切割声，17：敲击声，18：人声*/
    int type;
    QString typeName;
} VOCAL_PRINT_REAL;

//===========================================气象六参参数、数据=================================//
typedef struct
{
    QString nTimeStep;  //时间
    float temperature;  //温度
    float humidity;     //湿度
    float air_P;        //气压
    float windSpeed;    //风速
    float windDirection;//风向
    float rainFall;     //雨量
} WEATHER_SIX_REAL;

class parmSql
{
public:
    parmSql();

    void mySqlDatebase_Init(void);

    void insertHistory_Sql(uint8_t target);       //插入日志

public:
    QSqlDatabase historydb;

    QSqlDatabase paramdb;

    AIHUA_DATA_OCTAVE aihua_OctaveData;

    AIHUA_DATA aihua_statisData;

    AIHUA_DATA_REAL aihua_realData;

    HISTORY_CONFIG history_config;

    WEATHER_SIX_REAL weather_realData;
};

#endif // PARAM_H
