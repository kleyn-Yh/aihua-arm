#include "hiswindow.h"
#include "ui_hiswindow.h"

#include "parmSql.h"
#include <QSqlRecord>
#include <QDebug>
#include <QScrollBar>

Hiswindow::Hiswindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Hiswindow)
{
    ui->setupUi(this);

    // 获取垂直滚动条并设置宽度
    QScrollBar *verticalScrollBar = ui->tableWidget->verticalScrollBar();
    verticalScrollBar->setStyleSheet("QScrollBar:vertical { width: 22px; }");

    // 获取水平滚动条并设置高度
    QScrollBar *horizontalScrollBar = ui->tableWidget->horizontalScrollBar();
    horizontalScrollBar->setStyleSheet("QScrollBar:horizontal { height: 22px; }");

    // 获取垂直和水平表头
    QHeaderView *horizontalHeader = ui->tableWidget->horizontalHeader();
    QHeaderView *verticalHeader = ui->tableWidget->verticalHeader();

    // 设置表头字体大小
    QFont font = horizontalHeader->font();
    font.setPointSize(12);  // 设置字体大小为 12
    horizontalHeader->setFont(font);
    verticalHeader->setFont(font);
}

Hiswindow::~Hiswindow()
{
    delete ui;
}

void Hiswindow::setCurTime(QString curYear, QString curHour)
{
    ui->label_year->setText(curYear);
    ui->label_hour->setText(curHour);
}

void Hiswindow::setWindowStyle(bool enable)
{
    if(enable == true)
    {
        ui->HistoryBtn->setEnabled(true);  // 启用按钮
    }
    else
    {
        ui->HistoryBtn->setEnabled(false);  // 不启用按钮
        ui->HistoryBtn->setStyleSheet("QPushButton { color: red; }");
    }
}

void Hiswindow::on_MainBtn_clicked()
{
    emit gotoMainPage();
}

void Hiswindow::on_OpsBtn_clicked()
{
    emit gotoOpsPage();
}

void Hiswindow::on_SetBtn_clicked()
{
    emit gotoSetPage();
}

void Hiswindow::on_s_Btn_clicked()
{
    ui->label_title->setText("瞬时声级");
    // 1. 确保SQLite驱动已加载
    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        qWarning() << "SQLite driver not available!";
        return;
    }
    // 2. 连接数据库（避免重复连接名）
    QSqlDatabase db = QSqlDatabase::database("myHistoryData.db", false);  // 检查已有连接
    if (!db.isValid()) {
        db = QSqlDatabase::addDatabase("QSQLITE", "myHistoryData.db");  // 创建新的连接
        db.setDatabaseName("./sqls/myHistoryData.db");

        if (!db.open()) {
            qWarning() << "Error: Could not open database";
            return;
        }
    }
    // 3. 执行查询
    QSqlQuery query(db);
    QString tableName = "SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_REAL_SQL'";  // 数据库中的表名
    if (!query.exec(tableName)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 4. 执行实际查询来获取数据
    QString dataQuery = "SELECT * FROM HISTORY_REAL_SQL ORDER BY id DESC"; // 查询所有数据
    if (!query.exec(dataQuery)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 5. 设置QTableWidget
    int columnCount = query.record().count() - 1;  // 获取列数
    ui->tableWidget->setColumnCount(columnCount);
    ui->tableWidget->setHorizontalHeaderLabels({"时间","模式","LAF","LAS","LAI","LCF","LCS","LCI","LZF","LZS","LZI","LAeq1s","LCeq1s","LZeq1s"});
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnWidth(0, 220);
    for(int i=1; i< columnCount; i++)
    {
        ui->tableWidget->setColumnWidth(i, 66);
    }
     // 6. 填充tablewidget内容
    QString formattedValue;
    int row = 0;
    while(query.next())
    {
        ui->tableWidget->setRowCount(row+1);
        for(int column = 1; column < 3; column++)
        {
            QTableWidgetItem *item = new QTableWidgetItem(query.value(column).toString());
            ui->tableWidget->setItem(row,column-1,item);
        }
        for(int column = 3; column < query.record().count(); column++)
        {
            if (query.isNull(column)) {
                formattedValue = "N/A";  // 例如，如果是 NULL，显示 "N/A"
            } else {
                double value = query.value(column).toDouble();
                formattedValue = QString::number(value, 'f', 1);  // 保留一位小数
            }
            QTableWidgetItem *item = new QTableWidgetItem(formattedValue);
            ui->tableWidget->setItem(row,column-1,item);
        }
        row++;
        if(row > 600)
        {
            qWarning() << "搜索的数据量大于600";
            return;
        }
    }
}

void Hiswindow::on_m_Btn_clicked()
{
    ui->label_title->setText("等效声级");
    // 1. 确保SQLite驱动已加载
    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        qWarning() << "SQLite driver not available!";
        return;
    }
    // 2. 连接数据库（避免重复连接名）
    QSqlDatabase db = QSqlDatabase::database("myHistoryData.db", false);  // 检查已有连接
    if (!db.isValid()) {
        db = QSqlDatabase::addDatabase("QSQLITE", "myHistoryData.db");  // 创建新的连接
        db.setDatabaseName("./sqls/myHistoryData.db");

        if (!db.open()) {
            qWarning() << "Error: Could not open database";
            return;
        }
    }
    // 3. 执行查询
    QSqlQuery query(db);
    QString tableName = "SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_MIN_SQL'";  // 数据库中的表名
    if (!query.exec(tableName)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 4. 执行实际查询来获取数据
    QString dataQuery = "SELECT * FROM HISTORY_MIN_SQL ORDER BY id DESC"; // 查询所有数据
    if (!query.exec(dataQuery)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 5. 设置QTableWidget
    int columnCount = query.record().count() - 1;  // 获取列数
    ui->tableWidget->setColumnCount(columnCount);
    ui->tableWidget->setHorizontalHeaderLabels({"时间","模式","L5","L10","L50","L90","L95","Leq","SD","Lmax","Lmin","SEL"});
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnWidth(0, 220);
    for(int i=1; i< columnCount; i++)
    {
        ui->tableWidget->setColumnWidth(i, 66);
    }
    // 6. 填充tablewidget内容
    QString formattedValue;
    int row = 0;
    while(query.next())
    {
        ui->tableWidget->setRowCount(row+1);
        for(int column = 1; column < 3; column++)
        {
            QTableWidgetItem *item = new QTableWidgetItem(query.value(column).toString());
            ui->tableWidget->setItem(row,column-1,item);
        }
        for(int column = 3; column < query.record().count(); column++)
        {
            if (query.isNull(column)) {
                formattedValue = "N/A";  // 例如，如果是 NULL，显示 "N/A"
            } else {
                double value = query.value(column).toDouble();
                formattedValue = QString::number(value, 'f', 1);  // 保留一位小数
            }
            QTableWidgetItem *item = new QTableWidgetItem(formattedValue);
            ui->tableWidget->setItem(row,column-1,item);
        }
        row++;
        if(row > 600)
        {
            qWarning() << "搜索的数据量大于600";
            return;
        }
    }
}

void Hiswindow::on_h_Btn_clicked()
{
    ui->label_title->setText("时统计声级");
    // 1. 确保SQLite驱动已加载
    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        qWarning() << "SQLite driver not available!";
        return;
    }
    // 2. 连接数据库（避免重复连接名）
    QSqlDatabase db = QSqlDatabase::database("myHistoryData.db", false);  // 检查已有连接
    if (!db.isValid()) {
        db = QSqlDatabase::addDatabase("QSQLITE", "myHistoryData.db");  // 创建新的连接
        db.setDatabaseName("./sqls/myHistoryData.db");

        if (!db.open()) {
            qWarning() << "Error: Could not open database";
            return;
        }
    }
    // 3. 执行查询
    QSqlQuery query(db);
    QString tableName = "SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_HOUR_SQL'";  // 数据库中的表名
    if (!query.exec(tableName)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 4. 执行实际查询来获取数据
    QString dataQuery = "SELECT * FROM HISTORY_HOUR_SQL ORDER BY id DESC"; // 查询所有数据
    if (!query.exec(dataQuery)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 5. 设置QTableWidget
    int columnCount = query.record().count() - 1;  // 获取列数
    ui->tableWidget->setColumnCount(columnCount);
    ui->tableWidget->setHorizontalHeaderLabels({"时间","模式","L5","L10","L50","L90","L95","Leq","SD","Lmax","Lmin","SEL"});
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnWidth(0, 220);
    for(int i=1; i< columnCount; i++)
    {
        ui->tableWidget->setColumnWidth(i, 66);
    }
    // 6. 填充tablewidget内容
    QString formattedValue;
    int row = 0;
    while(query.next())
    {
        ui->tableWidget->setRowCount(row+1);
        for(int column = 1; column < 3; column++)
        {
            QTableWidgetItem *item = new QTableWidgetItem(query.value(column).toString());
            ui->tableWidget->setItem(row,column-1,item);
        }
        for(int column = 3; column < query.record().count(); column++)
        {
            if (query.isNull(column)) {
                formattedValue = "N/A";  // 例如，如果是 NULL，显示 "N/A"
            } else {
                double value = query.value(column).toDouble();
                formattedValue = QString::number(value, 'f', 1);  // 保留一位小数
            }
            QTableWidgetItem *item = new QTableWidgetItem(formattedValue);
            ui->tableWidget->setItem(row,column-1,item);
        }
        row++;
        if(row > 600)
        {
            qWarning() << "搜索的数据量大于600";
            return;
        }
    }
}

void Hiswindow::on_d_Btn_clicked()
{
    ui->label_title->setText("时统计声级");
    // 1. 确保SQLite驱动已加载
    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        qWarning() << "SQLite driver not available!";
        return;
    }
    // 2. 连接数据库（避免重复连接名）
    QSqlDatabase db = QSqlDatabase::database("myHistoryData.db", false);  // 检查已有连接
    if (!db.isValid()) {
        db = QSqlDatabase::addDatabase("QSQLITE", "myHistoryData.db");  // 创建新的连接
        db.setDatabaseName("./sqls/myHistoryData.db");

        if (!db.open()) {
            qWarning() << "Error: Could not open database";
            return;
        }
    }
    // 3. 执行查询
    QSqlQuery query(db);
    QString tableName = "SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_DAY_SQL'";  // 数据库中的表名
    if (!query.exec(tableName)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 4. 执行实际查询来获取数据
    QString dataQuery = "SELECT * FROM HISTORY_DAY_SQL ORDER BY id DESC"; // 查询所有数据
    if (!query.exec(dataQuery)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 5. 设置QTableWidget
    int columnCount = query.record().count() - 1;  // 获取列数
    ui->tableWidget->setColumnCount(columnCount);
    ui->tableWidget->setHorizontalHeaderLabels({"时间","模式","L5","L10","L50","L90","L95","Leq","SD","Lmax","Lmin","SEL",
                                                "Ldmax","Ldmin","Lnmax","Lnmin","Ld","Ldn","Ln"});
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnWidth(0, 220);
    for(int i=1; i< columnCount; i++)
    {
        ui->tableWidget->setColumnWidth(i, 66);
    }
    // 6. 填充tablewidget内容
    QString formattedValue;
    int row = 0;
    while(query.next())
    {
        ui->tableWidget->setRowCount(row+1);
        for(int column = 1; column < 3; column++)
        {
            QTableWidgetItem *item = new QTableWidgetItem(query.value(column).toString());
            ui->tableWidget->setItem(row,column-1,item);
        }
        for(int column = 3; column < query.record().count(); column++)
        {
            if (query.isNull(column)) {
                formattedValue = "N/A";  // 例如，如果是 NULL，显示 "N/A"
            } else {
                double value = query.value(column).toDouble();
                formattedValue = QString::number(value, 'f', 1);  // 保留一位小数
            }
            QTableWidgetItem *item = new QTableWidgetItem(formattedValue);
            ui->tableWidget->setItem(row,column-1,item);
        }
        row++;
        if(row > 600)
        {
            qWarning() << "搜索的数据量大于600";
            return;
        }
    }
}

void Hiswindow::on_Btn1_1_clicked()
{
    ui->label_title->setText("1/3倍频程");
    // 1. 确保SQLite驱动已加载
    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        qWarning() << "SQLite driver not available!";
        return;
    }
    // 2. 连接数据库（避免重复连接名）
    QSqlDatabase db = QSqlDatabase::database("myHistoryData.db", false);  // 检查已有连接
    if (!db.isValid()) {
        db = QSqlDatabase::addDatabase("QSQLITE", "myHistoryData.db");  // 创建新的连接
        db.setDatabaseName("./sqls/myHistoryData.db");

        if (!db.open()) {
            qWarning() << "Error: Could not open database";
            return;
        }
    }
    // 3. 执行查询
    QSqlQuery query(db);
    QString tableName = "SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_OCTAVE1_SQL'";  // 数据库中的表名
    if (!query.exec(tableName)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 4. 执行实际查询来获取数据
    QString dataQuery = "SELECT * FROM HISTORY_OCTAVE1_SQL ORDER BY id DESC"; // 查询所有数据
    if (!query.exec(dataQuery)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 5. 设置QTableWidget
    int columnCount = query.record().count() - 1;  // 获取列数
    ui->tableWidget->setColumnCount(columnCount);
    ui->tableWidget->setHorizontalHeaderLabels({"时间","模式","16000Hz","8000Hz","4000Hz","2000Hz","1000Hz","500Hz","250Hz",
                                                "125Hz","63Hz","31.5Hz","16Hz","8Hz","LAF","LCF","LZF"});
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnWidth(0, 220);
    for(int i=1; i< columnCount; i++)
    {
        ui->tableWidget->setColumnWidth(i, 80);
    }
    // 6. 填充tablewidget内容
    QString formattedValue;
    int row = 0;
    while(query.next())
    {
        ui->tableWidget->setRowCount(row+1);
        for(int column = 1; column < 3; column++)
        {
            QTableWidgetItem *item = new QTableWidgetItem(query.value(column).toString());
            ui->tableWidget->setItem(row,column-1,item);
        }
        for(int column = 3; column < query.record().count(); column++)
        {
            if (query.isNull(column)) {
                formattedValue = "N/A";  // 例如，如果是 NULL，显示 "N/A"
            } else {
                double value = query.value(column).toDouble();
                formattedValue = QString::number(value, 'f', 1);  // 保留一位小数
            }
            QTableWidgetItem *item = new QTableWidgetItem(formattedValue);
            ui->tableWidget->setItem(row,column-1,item);
        }
        row++;
        if(row > 600)
        {
            qWarning() << "搜索的数据量大于600";
            return;
        }
    }
}

void Hiswindow::on_Btn1_3_clicked()
{
    ui->label_title->setText("1/3倍频程");
    // 1. 确保SQLite驱动已加载
    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        qWarning() << "SQLite driver not available!";
        return;
    }
    // 2. 连接数据库（避免重复连接名）
    QSqlDatabase db = QSqlDatabase::database("myHistoryData.db", false);  // 检查已有连接
    if (!db.isValid()) {
        db = QSqlDatabase::addDatabase("QSQLITE", "myHistoryData.db");  // 创建新的连接
        db.setDatabaseName("./sqls/myHistoryData.db");

        if (!db.open()) {
            qWarning() << "Error: Could not open database";
            return;
        }
    }
    // 3. 执行查询
    QSqlQuery query(db);
    QString tableName = "SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_OCTAVE3_SQL'";  // 数据库中的表名
    if (!query.exec(tableName)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 4. 执行实际查询来获取数据
    QString dataQuery = "SELECT * FROM HISTORY_OCTAVE3_SQL ORDER BY id DESC"; // 查询所有数据
    if (!query.exec(dataQuery)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 5. 设置QTableWidget
    int columnCount = query.record().count() - 1;  // 获取列数
    ui->tableWidget->setColumnCount(columnCount);
    ui->tableWidget->setHorizontalHeaderLabels({"时间","模式","20000Hz","16000Hz","12500Hz","10000Hz","8000Hz","6300Hz","5000Hz","4000Hz","3150Hz","2500Hz",
                                               "2000Hz","1600Hz","1250Hz","1000Hz","800Hz","630Hz","500Hz","400Hz","315Hz","250Hz","200Hz","160Hz","125Hz",
                                               "100Hz","80Hz","63Hz","50Hz","40Hz","31.5Hz","25Hz","20Hz","16Hz","12.5Hz","10Hz","8Hz","6.3Hz","5Hz",
                                               "LAF","LCF","LZF"});
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnWidth(0, 220);
    for(int i=1; i< columnCount; i++)
    {
        ui->tableWidget->setColumnWidth(i, 80);
    }
    // 6. 填充tablewidget内容
    QString formattedValue;
    int row = 0;
    while(query.next())
    {
        ui->tableWidget->setRowCount(row+1);
        for(int column = 1; column < 3; column++)
        {
            QTableWidgetItem *item = new QTableWidgetItem(query.value(column).toString());
            ui->tableWidget->setItem(row,column-1,item);
        }
        for(int column = 3; column < query.record().count(); column++)
        {
            if (query.isNull(column)) {
                formattedValue = "N/A";  // 例如，如果是 NULL，显示 "N/A"
            } else {
                double value = query.value(column).toDouble();
                formattedValue = QString::number(value, 'f', 1);  // 保留一位小数
            }
            QTableWidgetItem *item = new QTableWidgetItem(formattedValue);
            ui->tableWidget->setItem(row,column-1,item);
        }
        row++;
        if(row > 600)
        {
            qWarning() << "搜索的数据量大于600";
            return;
        }
    }
}

void Hiswindow::on_Btn_Weather_clicked()
{
    ui->label_title->setText("气象六参");
    // 1. 确保SQLite驱动已加载
    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        qWarning() << "SQLite driver not available!";
        return;
    }
    // 2. 连接数据库（避免重复连接名）
    QSqlDatabase db = QSqlDatabase::database("myHistoryData.db", false);  // 检查已有连接
    if (!db.isValid()) {
        db = QSqlDatabase::addDatabase("QSQLITE", "myHistoryData.db");  // 创建新的连接
        db.setDatabaseName("./sqls/myHistoryData.db");

        if (!db.open()) {
            qWarning() << "Error: Could not open database";
            return;
        }
    }
    // 3. 执行查询
    QSqlQuery query(db);
    QString tableName = "SELECT name FROM sqlite_master WHERE type='table' AND name='HISTORY_WEATHER_SQL'";  // 数据库中的表名
    if (!query.exec(tableName)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 4. 执行实际查询来获取数据
    QString dataQuery = "SELECT * FROM HISTORY_WEATHER_SQL ORDER BY id DESC"; // 查询所有数据
    if (!query.exec(dataQuery)) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }
    // 5. 设置QTableWidget
    int columnCount = query.record().count() - 1;  // 获取列数
    ui->tableWidget->setColumnCount(columnCount);
    ui->tableWidget->setHorizontalHeaderLabels({"时间","温度","湿度","气压","风速","风向","雨量"});
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnWidth(0, 220);
    for(int i=1; i< columnCount; i++)
    {
        ui->tableWidget->setColumnWidth(i, 80);
    }
    // 6. 填充tablewidget内容
    QString formattedValue;
    int row = 0;
    while(query.next())
    {
        ui->tableWidget->setRowCount(row+1);
        for(int column = 1; column < 2; column++)
        {
            QTableWidgetItem *item = new QTableWidgetItem(query.value(column).toString());
            ui->tableWidget->setItem(row,column-1,item);
        }
        for(int column = 2; column < query.record().count(); column++)
        {
            if (query.isNull(column)) {
                formattedValue = "N/A";  // 例如，如果是 NULL，显示 "N/A"
            } else {
                double value = query.value(column).toDouble();
                formattedValue = QString::number(value, 'f', 2);  // 保留一位小数
            }
            QTableWidgetItem *item = new QTableWidgetItem(formattedValue);
            ui->tableWidget->setItem(row,column-1,item);
        }
        row++;
        if(row > 600)
        {
            qWarning() << "搜索的数据量大于600";
            return;
        }
    }
}
