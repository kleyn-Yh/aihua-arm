#include "parmSql.h"
#include <QDebug>

parmSql::parmSql()
{
    mySqlDatebase_Init();
}

void parmSql::mySqlDatebase_Init(void)
{
    QString filePath = QString("./sqls/");
    QDir dir(filePath);
    if(!dir.exists()){
        bool ok = dir.mkpath(filePath);
        if(!ok){
            qWarning() << "SQL filePath error!";
            return;
        }
    }
    historydb = QSqlDatabase::addDatabase("QSQLITE","myHistoryData.db");
    historydb.setDatabaseName("./sqls/myHistoryData.db");
    if(!historydb.open())
    {
        qWarning() << "myHistoryData.db open error!" << historydb.lastError();
        return;
    }
    //访问数据库的操作主要包括：创建表 向数据库中插入 数据、删除数据、更新数据、查询数据
    //对于数据库中的表,通常只需要创建一次,而其他的操作可以重复
    QSqlQuery query_history(historydb);//在创建该对象时，系统自动完成跟数据库的关联
    /* 实时数据 */ /* 查询是否建立了表格，没有建立则建立 */
    QString cmd_str_real = QString("SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_REAL_SQL'");
    if(!(query_history.exec(cmd_str_real) && query_history.next()))  //如果表格没有被创建
    {
        qWarning() << "HISTORY_REAL_SQL table does not exist";
        QString sqlCreate = QString("CREATE TABLE HISTORY_REAL_SQL(id INTEGER PRIMARY KEY AUTOINCREMENT,"
                                    "nTimeStep QString, mode QString, LAF float, LAS float,LAI float, "
                                    "LCF float, LCS float, LCI float, LZF float, LZS float, LZI float, "
                                    "LAeq1s float, LCeq1s float, LZeq1s float);");
        query_history.exec(sqlCreate);
    }
    /* 天数据 */ /* 查询是否建立了表格，没有建立则建立 */
    QString cmd_str_day = QString("SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_DAY_SQL'");
    if(!(query_history.exec(cmd_str_day) && query_history.next()))  //如果表格没有被创建
    {
        qWarning() << "HISTORY_DAY_SQL table does not exist";
        QString sqlCreate = QString("CREATE TABLE HISTORY_DAY_SQL(id INTEGER PRIMARY KEY,"
                                    "nTimeStep QString, mode QString, L5 float, L10 float, L50 float, "
                                    "L90 float, L95 float, Leq float, SD float, Lmax float, Lmin float,"
                                    "SEL float, Ldmax float, Ldmin float, Lnmax float, Lnmin float,"
                                    "Ld float, Ldn float, Ln float);");
        query_history.exec(sqlCreate);
    }
    /* 小时数据 */ /* 查询是否建立了表格，没有建立则建立 */
    QString cmd_str_hour = QString("SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_HOUR_SQL'");
    if(!(query_history.exec(cmd_str_hour) && query_history.next()))  //如果表格没有被创建
    {
        qWarning() << "HISTORY_HOUR_SQL table does not exist";
        QString sqlCreate = QString("CREATE TABLE HISTORY_HOUR_SQL(id INTEGER PRIMARY KEY,"
                                    "nTimeStep QString, mode QString, L5 float, L10 float, L50 float, L90 float, L95 float, "
                                    "Leq float, SD float, Lmax float, Lmin float, SEL float);");
        query_history.exec(sqlCreate);
    }
    /* 分钟数据 */ /* 查询是否建立了表格，没有建立则建立 */
    QString cmd_str_min = QString("SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_MIN_SQL'");
    if(!(query_history.exec(cmd_str_min) && query_history.next()))  //如果表格没有被创建
    {
        qWarning() << "HISTORY_MIN_SQL table does not exist";
        QString sqlCreate = QString("CREATE TABLE HISTORY_MIN_SQL(id INTEGER PRIMARY KEY AUTOINCREMENT,"
                                    "nTimeStep QString, mode QString, L5 float, L10 float, L50 float, L90 float, L95 float, "
                                    "Leq float, SD float, Lmax float, Lmin float, SEL float);");
        query_history.exec(sqlCreate);
    }
    /* 倍频程1 */ /* 查询是否建立了表格，没有建立则建立 */
    QString cmd_str_octave1 = QString("SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_OCTAVE1_SQL'");
    if(!(query_history.exec(cmd_str_octave1) && query_history.next()))  //如果表格没有被创建
    {
        qWarning() << "HISTORY_OCTAVE1_SQL table does not exist";
        QString sqlCreate = QString("CREATE TABLE HISTORY_OCTAVE1_SQL(id INTEGER PRIMARY KEY AUTOINCREMENT,"
                                    "nTimeStep QString, mode QString, L16000Hz float, L8000Hz float, L4000Hz float, "
                                    "L2000Hz float, L1000Hz float, L500Hz float, L250Hz float, L125Hz float, L63Hz float,"
                                    "L31_5Hz float, L16Hz float, L8Hz float, LAF float, LCF float, LZF float);");
        query_history.exec(sqlCreate);
    }
    /* 倍频程3 */ /* 查询是否建立了表格，没有建立则建立 */
    QString cmd_str_octave3 = QString("SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_OCTAVE3_SQL'");
    if(!(query_history.exec(cmd_str_octave3) && query_history.next()))  //如果表格没有被创建
    {
        qWarning() << "HISTORY_OCTAVE3_SQL table does not exist";
        QString sqlCreate = QString("CREATE TABLE HISTORY_OCTAVE3_SQL(id INTEGER PRIMARY KEY AUTOINCREMENT,"
                                    "nTimeStep QString, mode QString, L20000Hz float, L16000Hz float, L12500Hz float, L10000Hz float, L8000Hz float, "
                                    "L6300Hz float, L5000Hz float, L4000Hz float, L3150Hz float, L2500Hz float, L2000Hz float, L1600Hz float, L1250Hz float, "
                                    "L1000Hz float, L800Hz float, L630Hz float, L500Hz float, L400Hz float, L315Hz float, L250Hz float, L200Hz float, L160Hz float, "
                                    "L125Hz float, L100Hz float, L80Hz float, L63Hz float, L50Hz float, L40Hz float, L31_5Hz float, L25Hz float, L20Hz float, "
                                    "L16Hz float, L12_5Hz float, L10Hz float, L8Hz float, L6_3Hz float, L5Hz float, LAF float, LCF float, LZF float);");
        query_history.exec(sqlCreate);
    }

    /* 气象六参 */ /* 查询是否建立了表格，没有建立则建立 */
    QString cmd_str_weather = QString("SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_WEATHER_SQL'");
    if(!(query_history.exec(cmd_str_weather) && query_history.next()))  //如果表格没有被创建
    {
        qWarning() << "HISTORY_WEATHER_SQL table does not exist";
        QString sqlCreate = QString("CREATE TABLE HISTORY_WEATHER_SQL(id INTEGER PRIMARY KEY AUTOINCREMENT,"
                                    "nTimeStep QString, temperature float, humidity float, air_P float, "
                                    "windSpeed float, windDirection float, rainFall float);");
        query_history.exec(sqlCreate);
    }

    /* ========================================配置参数============================================ */
    QString cmd_str_param = QString("SELECT name FROM sqlite_master WHERE type='table' AND name='CONFIG_PARAM_SQL'");
    //查询是否建立了表格，没有建立则建立
    if(!(query_history.exec(cmd_str_param) && query_history.next()))  //如果表格没有被创建
    {
        qWarning() << "CONFIG_PARAM_SQL table does not exist";
        history_config.real_id = 0;
        history_config.history_day_id = 0;
        history_config.history_hour_id = 0;
        history_config.history_min_id = 0;
        history_config.history_octave1_id = 0;
        history_config.history_octave3_id = 0;
        history_config.history_weather_id = 0;
        history_config.integral_mode = "A/F";
        //定义一条创建表的sql语句 表名: MYPARMCONFIG 表中的字段: id  name age
        QString sqlCreate = QString("CREATE TABLE CONFIG_PARAM_SQL(id INTEGER PRIMARY KEY,"
                                    "integral_mode QString, real_id int, history_day_id int, history_hour_id int, history_min_id int, history_octave1_id, history_octave3_id, history_weather_id);");
        query_history.exec(sqlCreate);
        QString insert_log = QString("insert into CONFIG_PARAM_SQL"
                                     "(integral_mode, real_id, history_day_id, history_hour_id, history_min_id, history_octave1_id, history_octave3_id, history_weather_id)"
                                    "values('%1','%2','%3','%4','%5','%6','%7','%8')").arg(history_config.integral_mode).arg(history_config.real_id)
                                    .arg(history_config.history_day_id).arg(history_config.history_hour_id).arg(history_config.history_min_id)
                                    .arg(history_config.history_octave1_id).arg(history_config.history_octave3_id).arg(history_config.history_weather_id);
        query_history.exec(insert_log);
    }
    else
    {
        QString select_all_sql = "select * from CONFIG_PARAM_SQL";
        query_history.prepare(select_all_sql);
        if(!query_history.exec())
        {
            qWarning() << query_history.lastError();
        }
        else
        {
            while(query_history.next()){
                history_config.integral_mode = query_history.value(1).toString();
                history_config.real_id = query_history.value(2).toInt();
                history_config.history_day_id = query_history.value(3).toInt();
                history_config.history_hour_id = query_history.value(4).toInt();
                history_config.history_min_id = query_history.value(5).toInt();
                history_config.history_octave1_id = query_history.value(6).toInt();
                history_config.history_octave3_id = query_history.value(7).toInt();
                history_config.history_weather_id = query_history.value(8).toInt();
            }
        }
    }
}

void parmSql::insertHistory_Sql(uint8_t target)//插入日志
{
    QSqlQuery query(historydb);
    QString cmdString;
    // 检查数据库连接
    if (!historydb.isOpen()) {
        qWarning() << "Database is not open!";
        return;
    }
    switch(target)
    {
    case HISTORY_REAL:
        cmdString = "INSERT INTO HISTORY_REAL_SQL (id, nTimeStep, mode, LAF, LAS, LAI, LCF, LCS, LCI, LZF, LZS, LZI, LAeq1s, LCeq1s, LZeq1s) "
                      "VALUES (:id, :nTimeStep, :mode, :LAF, :LAS, :LAI, :LCF, :LCS, :LCI, :LZF, :LZS, :LZI, :LAeq1s, :LCeq1s, :LZeq1s)";
        query.prepare(cmdString);
        // 绑定值
        history_config.real_id++;
        query.bindValue(":id", history_config.real_id);
        query.bindValue(":nTimeStep", aihua_realData.nTimeStep);
        query.bindValue(":mode", history_config.integral_mode);
        query.bindValue(":LAF", aihua_realData.LAF);
        query.bindValue(":LAS", aihua_realData.LAS);
        query.bindValue(":LAI", aihua_realData.LAI);
        query.bindValue(":LCF", aihua_realData.LCF);
        query.bindValue(":LCS", aihua_realData.LCS);
        query.bindValue(":LCI", aihua_realData.LCI);
        query.bindValue(":LZF", aihua_realData.LZF);
        query.bindValue(":LZS", aihua_realData.LZS);
        query.bindValue(":LZI", aihua_realData.LZI);
        query.bindValue(":LAeq1s", aihua_realData.LAeq1s);
        query.bindValue(":LCeq1s", aihua_realData.LCeq1s);
        query.bindValue(":LZeq1s", aihua_realData.LZeq1s);
        if(!query.exec())
        {
            qWarning() << "HISTORY_REAL_SQL insert error!";
        }
        qDebug() << "history_config.real_id = " << history_config.real_id;
        break;
    case HISTORY_MIN:
        cmdString = "INSERT INTO HISTORY_MIN_SQL (id, nTimeStep, mode, L5, L10, L50, L90, L95, Leq, SD, Lmax, Lmin, SEL) "
                      "VALUES (:id, :nTimeStep, :mode, :L5, :L10, :L50, :L90, :L95, :Leq, :SD, :Lmax, :Lmin, :SEL)";
        query.prepare(cmdString);
        // 绑定值
        history_config.history_min_id++;
        query.bindValue(":id", history_config.history_min_id);
        query.bindValue(":nTimeStep", aihua_statisData.nTimeStep);
        query.bindValue(":mode", history_config.integral_mode);
        query.bindValue(":L5", aihua_statisData.L5);
        query.bindValue(":L10", aihua_statisData.L10);
        query.bindValue(":L50", aihua_statisData.L50);
        query.bindValue(":L90", aihua_statisData.L90);
        query.bindValue(":L95", aihua_statisData.L95);
        query.bindValue(":Leq", aihua_statisData.Leq);
        query.bindValue(":SD", aihua_statisData.SD);
        query.bindValue(":Lmax", aihua_statisData.Lmax);
        query.bindValue(":Lmin", aihua_statisData.Lmin);
        query.bindValue(":SEL", aihua_statisData.SEL);
        if(!query.exec())
        {
            qWarning() << "HISTORY_REAL_SQL insert error!";
        }
        qDebug() << "history_config.history_min_id = " << history_config.history_min_id;
        break;
    case HISTORY_HOUR:
        cmdString = "INSERT INTO HISTORY_HOUR_SQL (id, nTimeStep, mode, L5, L10, L50, L90, L95, Leq, SD, Lmax, Lmin, SEL) "
                      "VALUES (:id, :nTimeStep, :mode, :L5, :L10, :L50, :L90, :L95, :Leq, :SD, :Lmax, :Lmin, :SEL)";
        query.prepare(cmdString);
        // 绑定值
        history_config.history_hour_id++;
        query.bindValue(":id", history_config.history_hour_id);
        query.bindValue(":nTimeStep", aihua_statisData.nTimeStep);
        query.bindValue(":mode", history_config.integral_mode);
        query.bindValue(":L5", aihua_statisData.L5);
        query.bindValue(":L10", aihua_statisData.L10);
        query.bindValue(":L50", aihua_statisData.L50);
        query.bindValue(":L90", aihua_statisData.L90);
        query.bindValue(":L95", aihua_statisData.L95);
        query.bindValue(":Leq", aihua_statisData.Leq);
        query.bindValue(":SD", aihua_statisData.SD);
        query.bindValue(":Lmax", aihua_statisData.Lmax);
        query.bindValue(":Lmin", aihua_statisData.Lmin);
        query.bindValue(":SEL", aihua_statisData.SEL);
        if(!query.exec())
        {
            qWarning() << "HISTORY_REAL_SQL insert error!";
        }
        qDebug() << "history_config.history_hour_id = " << history_config.history_hour_id;
        break;
    case HISTORY_DAY:
        cmdString = "INSERT INTO HISTORY_DAY_SQL (id, nTimeStep, mode, L5, L10, L50, L90, L95, Leq, SD, Lmax, Lmin, SEL, Ldmax, Ldmin, "
                      "Lnmax, Lnmin, Ld, Ldn, Ln) "
                      "VALUES (:id, :nTimeStep, :mode, :L5, :L10, :L50, :L90, :L95, :Leq, :SD, :Lmax, :Lmin, :SEL, :Ldmax, :Ldmin, "
                      ":Lnmax, :Lnmin, :Ld, :Ldn, :Ln)";
        query.prepare(cmdString);
        // 绑定值
        history_config.history_day_id++;
        query.bindValue(":id", history_config.history_day_id);
        query.bindValue(":nTimeStep", aihua_statisData.nTimeStep);
        query.bindValue(":mode", history_config.integral_mode);
        query.bindValue(":L5", aihua_statisData.L5);
        query.bindValue(":L10", aihua_statisData.L10);
        query.bindValue(":L50", aihua_statisData.L50);
        query.bindValue(":L90", aihua_statisData.L90);
        query.bindValue(":L95", aihua_statisData.L95);
        query.bindValue(":Leq", aihua_statisData.Leq);
        query.bindValue(":SD", aihua_statisData.SD);
        query.bindValue(":Lmax", aihua_statisData.Lmax);
        query.bindValue(":Lmin", aihua_statisData.Lmin);
        query.bindValue(":SEL", aihua_statisData.SEL);
        query.bindValue(":Ldmax", aihua_statisData.Ldmax);
        query.bindValue(":Ldmin", aihua_statisData.Ldmin);
        query.bindValue(":Lnmax", aihua_statisData.Lnmax);
        query.bindValue(":Lnmin", aihua_statisData.Lnmin);
        query.bindValue(":Ld", aihua_statisData.Ld);
        query.bindValue(":Ldn", aihua_statisData.Ldn);
        query.bindValue(":Ln", aihua_statisData.Ln);
        if(!query.exec())
        {
            qWarning() << "HISTORY_REAL_SQL insert error!";
        }
        qDebug() << "history_config.history_day_id = " << history_config.history_day_id;
        break;
    case HISTORY_OCTAVE1:
        cmdString = "INSERT INTO HISTORY_OCTAVE1_SQL(id, nTimeStep, mode, L16000Hz, L8000Hz, L4000Hz, L2000Hz, L1000Hz, L500Hz, L250Hz, L125Hz, L63Hz, L31_5Hz, L16Hz, L8Hz, LAF, LCF, LZF) "
                      "VALUES (:id, :nTimeStep, :mode, :L16000Hz, :L8000Hz, :L4000Hz, :L2000Hz, :L1000Hz, :L500Hz, :L250Hz, :L125Hz, :L63Hz, :L31_5Hz, :L16Hz, :L8Hz, :LAF, :LCF, :LZF)";
        query.prepare(cmdString);
        // 绑定值
        history_config.history_octave1_id++;
        query.bindValue(":id", history_config.history_octave1_id);
        query.bindValue(":nTimeStep", aihua_OctaveData.nTimeStep);
        query.bindValue(":mode", history_config.integral_mode);
        query.bindValue(":L16000Hz", aihua_OctaveData.dataHz_1[0]);
        query.bindValue(":L8000Hz", aihua_OctaveData.dataHz_1[1]);
        query.bindValue(":L4000Hz", aihua_OctaveData.dataHz_1[2]);
        query.bindValue(":L2000Hz", aihua_OctaveData.dataHz_1[3]);
        query.bindValue(":L1000Hz", aihua_OctaveData.dataHz_1[4]);
        query.bindValue(":L500Hz", aihua_OctaveData.dataHz_1[5]);
        query.bindValue(":L250Hz", aihua_OctaveData.dataHz_1[6]);
        query.bindValue(":L125Hz", aihua_OctaveData.dataHz_1[7]);
        query.bindValue(":L63Hz", aihua_OctaveData.dataHz_1[8]);
        query.bindValue(":L31_5Hz", aihua_OctaveData.dataHz_1[9]);
        query.bindValue(":L16Hz", aihua_OctaveData.dataHz_1[10]);
        query.bindValue(":L8Hz", aihua_OctaveData.dataHz_1[11]);
        query.bindValue(":LAF", aihua_OctaveData.dataAcz[0]);
        query.bindValue(":LCF", aihua_OctaveData.dataAcz[1]);
        query.bindValue(":LZF", aihua_OctaveData.dataAcz[2]);

        if(!query.exec())
        {
            qWarning() << "HISTORY_OCTAVE1_SQL insert error!";
        }
        qDebug() << "history_config.history_octave1_id = " << history_config.history_octave1_id;
        break;
    case HISTORY_OCTAVE3:
        cmdString = "INSERT INTO HISTORY_OCTAVE3_SQL (id, nTimeStep, mode, L20000Hz, L16000Hz, L12500Hz, L10000Hz, L8000Hz, L6300Hz, L5000Hz, L4000Hz, L3150Hz,"
                    "L2500Hz, L2000Hz, L1600Hz, L1250Hz, L1000Hz, L800Hz, L630Hz, L500Hz, L400Hz, L315Hz, L250Hz, L200Hz, L160Hz, L125Hz, L100Hz, L80Hz, L63Hz, L50Hz, L40Hz, "
                    "L31_5Hz, L25Hz, L20Hz, L16Hz, L12_5Hz, L10Hz, L8Hz, L6_3Hz, L5Hz, LAF, LCF, LZF) "
                    "VALUES (:id, :nTimeStep, :mode, :L20000Hz, :L16000Hz, :L12500Hz, :L10000Hz, :L8000Hz, :L6300Hz, :L5000Hz, :L4000Hz, :L3150Hz,"
                    ":L2500Hz, :L2000Hz, :L1600Hz, :L1250Hz, :L1000Hz, :L800Hz, :L630Hz, :L500Hz, :L400Hz, :L315Hz, :L250Hz, :L200Hz, :L160Hz, :L125Hz, :L100Hz, :L80Hz, :L63Hz, :L50Hz, :L40Hz, "
                    ":L31_5Hz, :L25Hz, :L20Hz, :L16Hz, :L12_5Hz, :L10Hz, :L8Hz, :L6_3Hz, :L5Hz, :LAF, :LCF, :LZF)";
        query.prepare(cmdString);
        // 绑定值
        history_config.history_octave3_id++;
        query.bindValue(":id", history_config.history_octave3_id);
        query.bindValue(":nTimeStep", aihua_OctaveData.nTimeStep);
        query.bindValue(":mode", history_config.integral_mode);
        query.bindValue(":L20000Hz", aihua_OctaveData.dataHz_3[0]);
        query.bindValue(":L16000Hz", aihua_OctaveData.dataHz_3[1]);
        query.bindValue(":L12500Hz", aihua_OctaveData.dataHz_3[2]);
        query.bindValue(":L10000Hz", aihua_OctaveData.dataHz_3[3]);
        query.bindValue(":L8000Hz", aihua_OctaveData.dataHz_3[4]);
        query.bindValue(":L6300Hz", aihua_OctaveData.dataHz_3[5]);
        query.bindValue(":L5000Hz", aihua_OctaveData.dataHz_3[6]);
        query.bindValue(":L4000Hz", aihua_OctaveData.dataHz_3[7]);
        query.bindValue(":L3150Hz", aihua_OctaveData.dataHz_3[8]);
        query.bindValue(":L2500Hz", aihua_OctaveData.dataHz_3[9]);
        query.bindValue(":L2000Hz", aihua_OctaveData.dataHz_3[10]);
        query.bindValue(":L1600Hz", aihua_OctaveData.dataHz_3[11]);
        query.bindValue(":L1250Hz", aihua_OctaveData.dataHz_3[12]);
        query.bindValue(":L1000Hz", aihua_OctaveData.dataHz_3[13]);
        query.bindValue(":L800Hz", aihua_OctaveData.dataHz_3[14]);
        query.bindValue(":L630Hz", aihua_OctaveData.dataHz_3[15]);
        query.bindValue(":L500Hz", aihua_OctaveData.dataHz_3[16]);
        query.bindValue(":L400Hz", aihua_OctaveData.dataHz_3[17]);
        query.bindValue(":L315Hz", aihua_OctaveData.dataHz_3[18]);
        query.bindValue(":L250Hz", aihua_OctaveData.dataHz_3[19]);
        query.bindValue(":L200Hz", aihua_OctaveData.dataHz_3[20]);
        query.bindValue(":L160Hz", aihua_OctaveData.dataHz_3[21]);
        query.bindValue(":L125Hz", aihua_OctaveData.dataHz_3[22]);
        query.bindValue(":L100Hz", aihua_OctaveData.dataHz_3[23]);
        query.bindValue(":L80Hz", aihua_OctaveData.dataHz_3[24]);
        query.bindValue(":L63Hz", aihua_OctaveData.dataHz_3[25]);
        query.bindValue(":L50Hz", aihua_OctaveData.dataHz_3[26]);
        query.bindValue(":L40Hz", aihua_OctaveData.dataHz_3[27]);
        query.bindValue(":L31_5Hz", aihua_OctaveData.dataHz_3[28]);
        query.bindValue(":L25Hz", aihua_OctaveData.dataHz_3[29]);
        query.bindValue(":L20Hz", aihua_OctaveData.dataHz_3[30]);
        query.bindValue(":L16Hz", aihua_OctaveData.dataHz_3[31]);
        query.bindValue(":L12_5Hz", aihua_OctaveData.dataHz_3[32]);
        query.bindValue(":L10Hz", aihua_OctaveData.dataHz_3[33]);
        query.bindValue(":L8Hz", aihua_OctaveData.dataHz_3[34]);
        query.bindValue(":L6_3Hz", aihua_OctaveData.dataHz_3[35]);
        query.bindValue(":L5Hz", aihua_OctaveData.dataHz_3[36]);
        query.bindValue(":LAF", aihua_OctaveData.dataAcz[0]);
        query.bindValue(":LCF", aihua_OctaveData.dataAcz[1]);
        query.bindValue(":LZF", aihua_OctaveData.dataAcz[2]);

        if(!query.exec())
        {
            qWarning() << "HISTORY_OCTAVE3_SQL insert error!";
        }
        qDebug() << "history_config.history_octave3_id = " << history_config.history_octave3_id;
        break;
    case HISTORY_WEATHER:/* 气象六参 */
        cmdString = "INSERT INTO HISTORY_WEATHER_SQL(id, nTimeStep, temperature, humidity, air_P, windSpeed, windDirection, rainFall) "
                      "VALUES (:id, :nTimeStep, :temperature, :humidity, :air_P, :windSpeed, :windDirection, :rainFall)";
        query.prepare(cmdString);
        // 绑定值
        history_config.history_weather_id++;
        query.bindValue(":id", history_config.history_weather_id);
        query.bindValue(":nTimeStep", weather_realData.nTimeStep);
        query.bindValue(":temperature", weather_realData.temperature);
        query.bindValue(":humidity", weather_realData.humidity);
        query.bindValue(":air_P", weather_realData.air_P);
        query.bindValue(":windSpeed", weather_realData.windSpeed);
        query.bindValue(":windDirection", weather_realData.windDirection);
        query.bindValue(":rainFall", weather_realData.rainFall);

        if(!query.exec())
        {
            qWarning() << "HISTORY_WEATHER_SQL insert error!";
        }
        qDebug() << "history_config.history_weather_id = " << history_config.history_weather_id;
        break;
    default:
        break;
    }

    cmdString = "update CONFIG_PARAM_SQL set integral_mode = :integral_mode, real_id = :real_id, history_day_id = :history_day_id, history_hour_id = :history_hour_id, "
                "history_min_id = :history_min_id, history_octave1_id = :history_octave1_id, history_octave3_id = :history_octave3_id, history_weather_id = :history_weather_id where id = 1";
    //保存表CONFIG_PARAM_SQL
    query.prepare(cmdString);
    query.bindValue(":integral_mode", history_config.integral_mode);
    query.bindValue(":real_id", history_config.real_id);
    query.bindValue(":history_day_id", history_config.history_day_id);
    query.bindValue(":history_hour_id", history_config.history_hour_id);
    query.bindValue(":history_min_id", history_config.history_min_id);
    query.bindValue(":history_octave1_id", history_config.history_octave1_id);
    query.bindValue(":history_octave3_id", history_config.history_octave3_id);
    query.bindValue(":history_weather_id", history_config.history_weather_id);
    if(!query.exec())
    {
        qWarning() << "CONFIG_PARAM_SQL insert error!";
    }
}
