#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "ui_mainwindow.h"
#include <QMainWindow>
#include <QThread>
#include <QString>
#include <QDebug>

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDateTime>
#include <QTimer>

#include "opswindow.h"
#include "hiswindow.h"
#include "setwindow.h"

#include "ui_hiswindow.h"
#include "ui_opswindow.h"
#include "ui_setwindow.h"
//================================APP==========================
#include "mqttclient.h"
#include "httpclient.h"
#include "httpserver.h"
#include "tcpserver.h"
#include "parmSql.h"
//#include "camera.h"

//==============================HJ212==========================
#include <HJ212/user/userclientdevice.h>
#include <HJ212/user/userclienthandle.h>
#include <HJ212/user/userclientsocketlink.h>
#include <HJ212/user/usercombobox.h>
#include <HJ212/user/userserverhandle.h>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

enum Page {
    MainPage,
    HisPage,
    OpsPage,
    SetPage
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    MqttClient *mqttClient;

    HttpClient httpClient;

    TcpServer tcpServer;

    //Camera *camera;

private:
    Ui::MainWindow *ui;

    parmSql myParm;

    QTimer *Main_ControlTimer;      /* 事件定时器100ms */

    Hiswindow *hisPage = NULL;
    Setwindow *setPage = NULL;
    Opswindow *opsPage = NULL;

    /* HJ212客户端 */
    UserClientHandle *HJ212Client = nullptr;

private:
    void set_currentTimeToMQTT();   /* 设置爱华声级器时间 */

    QString contentPack(int cn,int type);    /* 平台报文内容打包 */

    QString realDataUploadPack();   /* 实时数据上报打包(2011) */

    QString dayDataUploadPack();    /* 日数据上报打包(2031) */

    QString  minuteDataUploadPack(int type);/* 分钟数据上报打包(2051) type: 1：等效声级 6：气象六参中的环境五参 7:气象六参中的降水监测一参*/

    QString hourDataUploadPack();   /* 小时数据上报打包(2061) */
private slots:
    void pageState(int page_close, int page_show);

    void onMessageReceived(const QString &message);

    void onConnected();

    void disConnected();

    void Main_ControlEvent();       /* 事件处理定时器，定时器 */

    void electricalCail();

    void frequencySpectrum();

    void sendDelayedSignal(void);

    void on_HistoryBtn_clicked();

    void on_OpsBtn_clicked();

    void on_SetBtn_clicked();

    void on_connectBtn_clicked();

    void on_pushButton_clicked();

    void jsonResponseReceived(const QJsonObject &json);

    void RxTcpto485Data(const QByteArray &data);

    void RxTcpto232Data(const QByteArray &data);

signals:

    void setCurTime(QString curYear, QString curHour);

    void setHistoryWindowStyle(bool enable);

    void setOpsWindowStyle(bool enable);

    void setSetWindowStyle(bool enable);

    void startRecording(QString startTime, QString endTime);
};
#endif // MAINWINDOW_H
