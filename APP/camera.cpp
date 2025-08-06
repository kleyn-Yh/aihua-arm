#include "camera.h"
#include <QDebug>

Camera::Camera(QObject *parent): QThread(parent),m_startThread(false)
{
    m_host = "10.10.10.220";
    m_port = 8000;
    m_username = "admin";
    m_password = "AHBL2023";
    m_startTime = "";
    m_endTime = "";
    QObject::connect(this, &Camera::doFinished, this, &Camera::onDoFinished);
    this->start();
}

Camera::~Camera()
{
    this->requestInterruption();
    this->wait();
}
/*
 * @功	能	重写 run() 函数
 * @参	数	无
 * */
void Camera::run(void)
{
    qInfo() << "Camera Thread started in thread:" << QThread::currentThreadId();
    while(!this->isInterruptionRequested())
    {
        if(!m_startThread)
        {
            QThread::msleep(20);
            continue;
        }
        DVR_PlayBackControl();
        m_startThread = false;
        // 发送信号
        emit doFinished();
    }
    qInfo() << "Camera Thread ended in thread:" << QThread::currentThreadId();
}

void Camera::startRecording(QString startTime, QString endTime)
{
    m_startTime = startTime;
    m_endTime = endTime;
    m_startThread = true;
}

void Camera::DVR_PlayBackControl(void)
{
    bool isok = NET_DVR_Init();
    if(isok)
    {
        qDebug() <<"SDK 初始化完成";
        //设置连接时间与重连时间
        NET_DVR_SetConnectTime(2000, 1);
        NET_DVR_SetReconnect(10000, true);

        NET_DVR_DEVICEINFO_V30 struDeviceInfo;
        lUserID = NET_DVR_Login_V30(const_cast<char*>(m_host.toUtf8().constData()), m_port, const_cast<char*>(m_username.toUtf8().constData()), const_cast<char*>(m_password.toUtf8().constData()),&struDeviceInfo);
        if(lUserID < 0)
        {
            qDebug() << "Login Faild:" << NET_DVR_GetLastError();
            NET_DVR_Cleanup();
            return;
        }
        else
        {
            qDebug() << "Login Sucessed!";
            //HWND hwnd = (HWND)ui->graphicsView->winId();

            // 将 QString 转换为 QDateTime 对象
            QDateTime dateTime_S = QDateTime::fromString(m_startTime, "yyyyMMddHHmmss");
            if (!dateTime_S.isValid()) {
                qWarning() << "dateTime_S Invalid date format";
                return ;
            }
            QDateTime dateTime_E = QDateTime::fromString(m_endTime, "yyyyMMddHHmmss");
            if (!dateTime_E.isValid()) {
                qWarning() << "dateTime_E Invalid date format";
                return ;
            }
            NET_DVR_PLAYCOND struDownloadCond = {};
            struDownloadCond.dwChannel=1;
            struDownloadCond.struStartTime.dwYear   = dateTime_S.date().year();
            struDownloadCond.struStartTime.dwMonth  = dateTime_S.date().month();
            struDownloadCond.struStartTime.dwDay    = dateTime_S.date().day();
            struDownloadCond.struStartTime.dwHour   = dateTime_S.time().hour();
            struDownloadCond.struStartTime.dwMinute = dateTime_S.time().minute();
            struDownloadCond.struStartTime.dwSecond = dateTime_S.time().second();
            struDownloadCond.struStopTime.dwYear    = dateTime_E.date().year();
            struDownloadCond.struStopTime.dwMonth   = dateTime_E.date().month();
            struDownloadCond.struStopTime.dwDay     = dateTime_E.date().day();
            struDownloadCond.struStopTime.dwHour    = dateTime_E.time().hour();
            struDownloadCond.struStopTime.dwMinute  = dateTime_E.time().minute();
            struDownloadCond.struStopTime.dwSecond  = dateTime_E.time().second();
            //按时间下载
            int hPlayback;
            QString downloadPath = "./" + m_startTime + ".mp4";
            hPlayback = NET_DVR_GetFileByTime_V40(lUserID, downloadPath.toUtf8().data(), &struDownloadCond);
            if(hPlayback < 0)
            {
                qDebug() << "NET_DVR_GetFileByTime_V40 fail,last error:" << NET_DVR_GetLastError();
                NET_DVR_Logout(lUserID);
                NET_DVR_Cleanup();
                return;
            }
            //开始下载
            if(!NET_DVR_PlayBackControl_V40(hPlayback, NET_DVR_PLAYSTART, NULL, 0, NULL,NULL))
            {
                qDebug() << "Play back control failed:" << NET_DVR_GetLastError();
                NET_DVR_Logout(lUserID);
                NET_DVR_Cleanup();
                return;
            }
            int nPos = 0;
            for(nPos = 0; nPos < 100&&nPos>=0; nPos = NET_DVR_GetDownloadPos(hPlayback))
            {
                if(nPos > 0)
                {
                    qDebug() << "Be downloading..." << nPos;
                }
                //Sleep(5000);  //millisecond
            }
            if(!NET_DVR_StopGetFile(hPlayback))
            {
                qDebug() << "failed to stop get file:" << NET_DVR_GetLastError();
                NET_DVR_Logout(lUserID);
                NET_DVR_Cleanup();
                return;
            }
            if(nPos<0||nPos>100)
            {
                qDebug() << "download err:" << NET_DVR_GetLastError();
                NET_DVR_Logout(lUserID);
                NET_DVR_Cleanup();
                return;
            }
            qDebug() << "Be downloading..." << nPos;
        }
    }
    else
    {
        qDebug() <<"SDK 初始化失败";
    }
}

void Camera::onDoFinished(void)
{
    qInfo() << "获取到录音文件...";
}
