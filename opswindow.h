#ifndef OPSWINDOW_H
#define OPSWINDOW_H

#include <QMainWindow>

namespace Ui {
class Opswindow;
}

class Opswindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit Opswindow(QWidget *parent = nullptr);
    ~Opswindow();

private:
    Ui::Opswindow *ui;

private slots:


    void on_MainBtn_clicked();

    void on_HistoryBtn_clicked();

    void on_SetBtn_clicked();

public slots:
    void setCurTime(QString curYear, QString curHour);

    void setWindowStyle(bool enable);

signals:
    void gotoMainPage();

    void gotoHisPage();

    void gotoSetPage();
};

#endif // OPSWINDOW_H
