#ifndef HISWINDOW_H
#define HISWINDOW_H

#include <QMainWindow>

#include "opswindow.h"

namespace Ui {
class Hiswindow;
}

class Hiswindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit Hiswindow(QWidget *parent = nullptr);
    ~Hiswindow();

signals:
    void gotoMainPage();

    void gotoOpsPage();

    void gotoSetPage();

private slots:


    void on_s_Btn_clicked();

    void on_m_Btn_clicked();

    void on_h_Btn_clicked();

    void on_d_Btn_clicked();

    void on_Btn1_1_clicked();

    void on_Btn1_3_clicked();

    void on_MainBtn_clicked();

    void on_OpsBtn_clicked();

    void on_SetBtn_clicked();

    void on_Btn_Weather_clicked();

public slots:
    void setCurTime(QString curYear, QString curHour);

    void setWindowStyle(bool enable);

private:
    Ui::Hiswindow *ui;

};

#endif // HISWINDOW_H
