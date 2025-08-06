#include "opswindow.h"
#include "ui_opswindow.h"

Opswindow::Opswindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Opswindow)
{
    ui->setupUi(this);
}

Opswindow::~Opswindow()
{
    delete ui;
}

void Opswindow::setCurTime(QString curYear, QString curHour)
{
    ui->label_year->setText(curYear);
    ui->label_hour->setText(curHour);
}

void Opswindow::setWindowStyle(bool enable)
{
    if(enable == true)
    {
        ui->OpsBtn->setEnabled(true);  // 启用按钮
    }
    else
    {
        ui->OpsBtn->setEnabled(false);  // 不启用按钮
        ui->OpsBtn->setStyleSheet("QPushButton { color: red; }");
    }
}

void Opswindow::on_MainBtn_clicked()
{
    emit gotoMainPage();
}

void Opswindow::on_HistoryBtn_clicked()
{
    emit gotoHisPage();
}

void Opswindow::on_SetBtn_clicked()
{
    emit gotoSetPage();
}

