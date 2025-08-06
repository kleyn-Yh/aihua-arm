#ifndef CAMERA_H
#define CAMERA_H

#include <QThread>
#include <QObject>
#include <atomic>
#include <QDateTime>

//视频录像
#include "hksdk/HCNetSDK.h"  // 海康威视 SDK 的头文件

class Camera : public QThread
{
    Q_OBJECT

public:
    explicit Camera(QObject *parent = nullptr);

    ~Camera();

    // 重写 run() 函数，线程将执行的代码放在这里
    void run(void) override;

private:
    std::atomic<bool> m_startThread;

    int lUserID;

    QString m_host;

    int m_port;

    QString m_username;

    QString m_password;

    QString m_startTime;

    QString m_endTime;
private:
    void DVR_PlayBackControl(void);

protected:


public slots:
    void startRecording(QString startTime, QString endTime);

private slots:
    // 相应计算完成结果
    void onDoFinished(void);

signals:
    // 发送计算完成信号
    void doFinished(void);
};

#endif // CAMERA_H
