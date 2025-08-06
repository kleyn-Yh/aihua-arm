#include "setwindow.h"


Setwindow::Setwindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Setwindow)
{
    ui->setupUi(this);
//    QVBoxLayout *layout = new QVBoxLayout(this);

    // 创建自定义的 MyLineEdit 控件
//    MyLineEdit *lineEdit = new MyLineEdit(this);
//    layout->addWidget(lineEdit);

    // 连接 clicked 信号到槽函数
    //connect(lineEdit, &MyLineEdit::clicked, this, &Setwindow::onLineEditClicked);

    // 在 QLineEdit 中重写 focusInEvent 函数
    ui->lineEdit->installEventFilter(this); // 安装事件过滤器
    ui->lineEdit_2->installEventFilter(this);
    ui->lineEdit_3->installEventFilter(this);
    ui->lineEdit_4->installEventFilter(this);
    ui->lineEdit_5->installEventFilter(this);
    ui->lineEdit_6->installEventFilter(this);
    ui->lineEdit_7->installEventFilter(this);
    ui->lineEdit_8->installEventFilter(this);
    ui->lineEdit_9->installEventFilter(this);
    ui->lineEdit_10->installEventFilter(this);
    ui->lineEdit_11->installEventFilter(this);
}

Setwindow::~Setwindow()
{
    delete ui;
}

void Setwindow::setCurTime(QString curYear, QString curHour)
{
    ui->label_year->setText(curYear);
    ui->label_hour->setText(curHour);
}

void Setwindow::setWindowStyle(bool enable)
{
    if(enable == true)
    {
        ui->SetBtn->setEnabled(true);  // 启用按钮
    }
    else
    {
        ui->SetBtn->setEnabled(false);  // 不启用按钮
        ui->SetBtn->setStyleSheet("QPushButton { color: red; }");
    }
}

bool Setwindow::eventFilter(QObject *watched, QEvent *event)
{
    if(event->type() == QEvent::FocusIn)
    {
        if((watched == ui->lineEdit)&&(placePoint != 1)){le=ui->lineEdit;placePoint = 1;openKeyBoard();}
        if((watched == ui->lineEdit_2)&&(placePoint != 2)){le=ui->lineEdit_2;placePoint = 2;openKeyBoard();}
        if((watched == ui->lineEdit_3)&&(placePoint != 3)){le=ui->lineEdit_3;placePoint = 3;openKeyBoard();}
        if((watched == ui->lineEdit_4)&&(placePoint != 4)){le=ui->lineEdit_4;placePoint = 4;openKeyBoard();}
        if((watched == ui->lineEdit_5)&&(placePoint != 5)){le=ui->lineEdit_5;placePoint = 5;openKeyBoard();}
        if((watched == ui->lineEdit_6)&&(placePoint != 6)){le=ui->lineEdit_6;placePoint = 6;openKeyBoard();}
        if((watched == ui->lineEdit_7)&&(placePoint != 7)){le=ui->lineEdit_7;placePoint = 7;openKeyBoard();}
        if((watched == ui->lineEdit_8)&&(placePoint != 8)){le=ui->lineEdit_8;placePoint = 8;openKeyBoard();}
        if((watched == ui->lineEdit_9)&&(placePoint != 9)){le=ui->lineEdit_9;placePoint = 9;openKeyBoard();}
        if((watched == ui->lineEdit_10)&&(placePoint != 10)){le=ui->lineEdit_10;placePoint = 10;openKeyBoard();}
        if((watched == ui->lineEdit_11)&&(placePoint != 11)){le=ui->lineEdit_11;placePoint = 11;openKeyBoard();}
    }
    return QObject::eventFilter(watched, event);
}

void Setwindow::on_MainBtn_clicked()
{
    emit gotoMainPage();
}

void Setwindow::on_HistoryBtn_clicked()
{
    emit gotoHisPage();
}

void Setwindow::on_OpsBtn_clicked()
{
    emit gotoOpsPage();
}

void Setwindow::on_pushButton_6_clicked()
{
    bool ok;
    freq1Spectrum.AnalysisMode = ui->comboBox_6->currentText();
    freq1Spectrum.AnalysisIndex = ui->comboBox->currentText();
    freq1Spectrum.DayStdValue = ui->lineEdit->text().toDouble(&ok);
    freq1Spectrum.NightStdValue = ui->lineEdit_2->text().toDouble(&ok);
    freq1Spectrum.OnTime = ui->lineEdit_3->text().toDouble(&ok);
    freq1Spectrum.AnalysisTime = ui->lineEdit_4->text().toDouble(&ok);
    if(ui->pushButton_4->isEnabled())
    {
        freq1Spectrum.StdOpen = true;
    }
    else
    {
        freq1Spectrum.StdOpen = false;
    }
    freq3Spectrum.AnalysisMode = ui->comboBox_7->currentText();
    freq3Spectrum.AnalysisIndex = ui->comboBox_2->currentText();
    freq3Spectrum.DayStdValue = ui->lineEdit_5->text().toDouble(&ok);
    freq3Spectrum.NightStdValue = ui->lineEdit_6->text().toDouble(&ok);
    freq3Spectrum.OnTime = ui->lineEdit_7->text().toDouble(&ok);
    freq3Spectrum.AnalysisTime = ui->lineEdit_8->text().toDouble(&ok);
    if(ui->pushButton_5->text() == "开启")
    {
        freq3Spectrum.StdOpen = true;
    }
    else
    {
        freq3Spectrum.StdOpen = false;
    }
    emit frequencySpectrum();
}

void Setwindow::on_pushButton_clicked()
{
    emit electricalCail();
}

void Setwindow::on_pushButton_4_clicked()
{
    if(ui->pushButton_4->text() == "开启")
    {
        ui->pushButton_4->setText("关闭");
        ui->pushButton_4->setStyleSheet("background-color: blue;");
    }
    else
    {
        ui->pushButton_4->setText("开启");
        ui->pushButton_4->setStyleSheet("background-color: red;");
    }
}

void Setwindow::on_pushButton_5_clicked()
{
    if(ui->pushButton_5->text() == "开启")
    {
        ui->pushButton_5->setText("关闭");
        ui->pushButton_5->setStyleSheet("background-color: blue;");
    }
    else
    {
        ui->pushButton_5->setText("开启");
        ui->pushButton_5->setStyleSheet("background-color: red;");
    }
}

void Setwindow::on_comboBox_6_activated(const QString &arg1)
{
    ui->comboBox->clear();
    if(arg1 == "LP")
    {
        ui->comboBox->addItem("LAFp");
        ui->comboBox->addItem("LASp");
        ui->comboBox->addItem("LAIp");
        ui->comboBox->addItem("LCFp");
        ui->comboBox->addItem("LCSp");
        ui->comboBox->addItem("LCIp");
        ui->comboBox->addItem("LZFp");
        ui->comboBox->addItem("LZSp");
        ui->comboBox->addItem("LZIp");
    }
    else if(arg1 == "OCT1")
    {
        ui->comboBox->addItem("16");
        ui->comboBox->addItem("31.5");
        ui->comboBox->addItem("63");
        ui->comboBox->addItem("125");
        ui->comboBox->addItem("250");
        ui->comboBox->addItem("500");
        ui->comboBox->addItem("1K");
        ui->comboBox->addItem("2K");
        ui->comboBox->addItem("4K");
        ui->comboBox->addItem("8K");
        ui->comboBox->addItem("16K");
    }
    else if(arg1 == "OCT3")
    {
        ui->comboBox->addItem("12.5");
        ui->comboBox->addItem("16");
        ui->comboBox->addItem("20");
        ui->comboBox->addItem("25");
        ui->comboBox->addItem("31.5");
        ui->comboBox->addItem("40");
        ui->comboBox->addItem("50");
        ui->comboBox->addItem("63");
        ui->comboBox->addItem("80");
        ui->comboBox->addItem("100");
        ui->comboBox->addItem("125");
        ui->comboBox->addItem("315");
        ui->comboBox->addItem("400");
        ui->comboBox->addItem("500");
        ui->comboBox->addItem("630");
        ui->comboBox->addItem("800");
        ui->comboBox->addItem("1K");
        ui->comboBox->addItem("1.25K");
        ui->comboBox->addItem("1.6K");
        ui->comboBox->addItem("2K");
        ui->comboBox->addItem("2.5K");
        ui->comboBox->addItem("3.15K");
        ui->comboBox->addItem("4K");
        ui->comboBox->addItem("5K");
        ui->comboBox->addItem("6.3K");
        ui->comboBox->addItem("8K");
        ui->comboBox->addItem("10K");
        ui->comboBox->addItem("12.5K");
        ui->comboBox->addItem("16K");
        ui->comboBox->addItem("20K");
    }
}

void Setwindow::on_comboBox_7_activated(const QString &arg1)
{
    ui->comboBox_2->clear();
    if(arg1 == "LP")
    {
        ui->comboBox_2->addItem("LAFp");
        ui->comboBox_2->addItem("LASp");
        ui->comboBox_2->addItem("LAIp");
        ui->comboBox_2->addItem("LCFp");
        ui->comboBox_2->addItem("LCSp");
        ui->comboBox_2->addItem("LCIp");
        ui->comboBox_2->addItem("LZFp");
        ui->comboBox_2->addItem("LZSp");
        ui->comboBox_2->addItem("LZIp");
    }
    else if(arg1 == "OCT1")
    {
        ui->comboBox_2->addItem("16");
        ui->comboBox_2->addItem("31.5");
        ui->comboBox_2->addItem("63");
        ui->comboBox_2->addItem("125");
        ui->comboBox_2->addItem("250");
        ui->comboBox_2->addItem("500");
        ui->comboBox_2->addItem("1K");
        ui->comboBox_2->addItem("2K");
        ui->comboBox_2->addItem("4K");
        ui->comboBox_2->addItem("8K");
        ui->comboBox_2->addItem("16K");
    }
    else if(arg1 == "OCT3")
    {
        ui->comboBox_2->addItem("12.5");
        ui->comboBox_2->addItem("16");
        ui->comboBox_2->addItem("20");
        ui->comboBox_2->addItem("25");
        ui->comboBox_2->addItem("31.5");
        ui->comboBox_2->addItem("40");
        ui->comboBox_2->addItem("50");
        ui->comboBox_2->addItem("63");
        ui->comboBox_2->addItem("80");
        ui->comboBox_2->addItem("100");
        ui->comboBox_2->addItem("125");
        ui->comboBox_2->addItem("315");
        ui->comboBox_2->addItem("400");
        ui->comboBox_2->addItem("500");
        ui->comboBox_2->addItem("630");
        ui->comboBox_2->addItem("800");
        ui->comboBox_2->addItem("1K");
        ui->comboBox_2->addItem("1.25K");
        ui->comboBox_2->addItem("1.6K");
        ui->comboBox_2->addItem("2K");
        ui->comboBox_2->addItem("2.5K");
        ui->comboBox_2->addItem("3.15K");
        ui->comboBox_2->addItem("4K");
        ui->comboBox_2->addItem("5K");
        ui->comboBox_2->addItem("6.3K");
        ui->comboBox_2->addItem("8K");
        ui->comboBox_2->addItem("10K");
        ui->comboBox_2->addItem("12.5K");
        ui->comboBox_2->addItem("16K");
        ui->comboBox_2->addItem("20K");
    }
}

void Setwindow::on_pushButton_13_clicked()
{
    if(ui->pushButton_13->text() == "开启")
    {
        ui->pushButton_13->setText("关闭");
        ui->pushButton_13->setStyleSheet("background-color: blue;");
    }
    else
    {
        ui->pushButton_13->setText("开启");
        ui->pushButton_13->setStyleSheet("background-color: red;");
    }
}

void Setwindow::openKeyBoard()
{
    //key.show();
}
