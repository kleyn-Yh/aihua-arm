#ifndef SETWINDOW_H
#define SETWINDOW_H
#include <QApplication>
#include <QObject>
#include <QMainWindow>
#include <parmSql.h>
#include "ui_setwindow.h"
#include <QDebug>
//#include <keyboard.h>
#include <QLineEdit>
#include <QEvent>

#include <QMouseEvent>

namespace Ui {
class Setwindow;
}

extern QLineEdit *le;

typedef struct
{
    QString AnalysisMode;
    QString AnalysisIndex;
    float DayStdValue;
    float NightStdValue;
    float OnTime;
    float AnalysisTime;
    bool StdOpen;
}FREQSPECTRUM;

class Setwindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit Setwindow(QWidget *parent = nullptr);
    ~Setwindow();

public:
    FREQSPECTRUM freq1Spectrum;

    FREQSPECTRUM freq3Spectrum;

    //KeyBoard key;


private:
    Ui::Setwindow *ui;

    int placePoint;

    void openKeyBoard();

private slots:

    void on_HistoryBtn_clicked();

    void on_MainBtn_clicked();

    void on_OpsBtn_clicked();

    void on_pushButton_6_clicked();

    void on_pushButton_13_clicked();

    void on_pushButton_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

    void on_comboBox_6_activated(const QString &arg1);

    void on_comboBox_7_activated(const QString &arg1);

public slots:
    void setCurTime(QString curYear, QString curHour);

    void setWindowStyle(bool enable);

signals:
    void gotoMainPage();

    void gotoHisPage();

    void gotoOpsPage();

    void electricalCail();//电校准

    void frequencySpectrum();//超标频谱
protected:
    // 重写 eventFilter 处理 QLineEdit 的焦点事件
    bool eventFilter(QObject *watched, QEvent *event);
};

#endif // SETWINDOW_H
