#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    Qt::WindowFlags flag=windowFlags();
    Qt::WindowFlags flags=flag|Qt::WindowMinMaxButtonsHint;
    setWindowFlags(flags);
    //==============================================MqttClient===================================//
    // 创建 MQTT 客户端并设置父对象为 nullptr
    mqttClient = new MqttClient(this);  // 这里没有指定父对象
    connect(mqttClient, &MqttClient::onConnect_sig, this, &MainWindow::onConnected);
    connect(mqttClient, &MqttClient::disConnect_sig, this, &MainWindow::disConnected);
    connect(mqttClient, &MqttClient::messageReceived_sig, this, &MainWindow::onMessageReceived);

    //==============================================HttpClient===================================//
    // 创建 HTTP 客户端链接
    connect(&httpClient, &HttpClient::jsonResponseReceived, this,&MainWindow::jsonResponseReceived);

    //==============================================TcpServer===================================//
    // 创建 TCP 服务器链接
    connect(&tcpServer, &TcpServer::Rx485Data, this,&MainWindow::RxTcpto485Data);
    connect(&tcpServer, &TcpServer::Rx232Data, this,&MainWindow::RxTcpto232Data);

    //==============================================HJ212Client===================================//
    // 创建 HJ212 客户端链接
    
    
    
    //===========================================================================================//
    Main_ControlTimer = new QTimer(this);
    connect(Main_ControlTimer, SIGNAL(timeout()), this, SLOT(Main_ControlEvent()));
    Main_ControlTimer->start(1000);         //开启1000ms定时器

    //===============================================Camera======================================//
    //camera = new Camera;
    //connect(this, &MainWindow::startRecording, camera, &Camera::startRecording);

    //===========================================================================================//
    hisPage=new Hiswindow(this);
    opsPage=new Opswindow(this);
    setPage=new Setwindow(this);
    //接收返回信号显示当前窗口
    connect(hisPage,&Hiswindow::gotoMainPage,this,[=](){pageState(HisPage, MainPage);});
    connect(hisPage,&Hiswindow::gotoOpsPage,this,[=](){pageState(HisPage, OpsPage);});
    connect(hisPage,&Hiswindow::gotoSetPage,this,[=](){pageState(HisPage, SetPage);});

    connect(opsPage,&Opswindow::gotoMainPage,this,[=](){pageState(OpsPage, MainPage);});
    connect(opsPage,&Opswindow::gotoHisPage,this,[=](){pageState(OpsPage, HisPage);});
    connect(opsPage,&Opswindow::gotoSetPage,this,[=](){pageState(OpsPage, SetPage);});

    connect(setPage,&Setwindow::gotoMainPage,this,[=](){pageState(SetPage, MainPage);});
    connect(setPage,&Setwindow::gotoHisPage,this,[=](){pageState(SetPage, HisPage);});
    connect(setPage,&Setwindow::gotoOpsPage,this,[=](){pageState(SetPage, OpsPage);});
    connect(setPage,&Setwindow::electricalCail,this,&MainWindow::electricalCail);
    connect(setPage,&Setwindow::frequencySpectrum,this,&MainWindow::frequencySpectrum);

    connect(this,&MainWindow::setCurTime,hisPage,&Hiswindow::setCurTime);
    connect(this,&MainWindow::setCurTime,opsPage,&Opswindow::setCurTime);
    connect(this,&MainWindow::setCurTime,setPage,&Setwindow::setCurTime);

    connect(this,&MainWindow::setHistoryWindowStyle,hisPage,&Hiswindow::setWindowStyle);
    connect(this,&MainWindow::setOpsWindowStyle,opsPage,&Opswindow::setWindowStyle);
    connect(this,&MainWindow::setSetWindowStyle,setPage,&Setwindow::setWindowStyle);

    ui->MainBtn->setEnabled(false);  // 不启用按钮
    ui->MainBtn->setStyleSheet("QPushButton { color: red; }");

    this->setGeometry(0, 0, 1024, 600);
    hisPage->setGeometry(0, 0, 1024, 600);
    opsPage->setGeometry(0, 0, 1024, 600);
    setPage->setGeometry(0, 0, 1024, 600);

    this->setWindowFlags(Qt::WindowMinMaxButtonsHint | Qt::WindowCloseButtonHint);
}

MainWindow::~MainWindow()
{
    delete ui;
}
/*
 * @功	能	主事件处理定时器
 * */
void MainWindow::Main_ControlEvent()
{
    /* 更新时间到屏幕上 */
    static int currentMinute = 0;
    QDateTime currentTime = QDateTime::currentDateTime();
    int newMinute = currentTime.time().minute();  // 获取分钟值
    if (newMinute != currentMinute) {
        currentMinute = newMinute;
        QString curYear = currentTime.toString("yyyy/MM/dd");
        QString curHour = currentTime.toString("HH:mm");
        ui->label_year->setText(curYear);
        ui->label_hour->setText(curHour);  // 如果分钟值变化了，更新显示
        emit setCurTime(curYear, curHour);
    }

    /* 同步事件到爱华声级器 */
    static int setTimeCount = 3600 - 5;
    if(ui->connectBtn->text() == "服务器已连接")
    {
        if(setTimeCount > 3600)
        {
            set_currentTimeToMQTT();
            setTimeCount = 0;
        }
        setTimeCount++;
    }
    //post请求
    static int sendCount = 0;
    if(sendCount >= 10)
    {
        httpClient.sendPostRequest("http://10.10.10.251:6712/AudioRecognize", "./f2.wav", "1");
        sendCount = 0;
        qDebug() << "post 请求";
    }
    sendCount++;
}
/*
 * @功	能	MQTT数据接收处理
 * */
void MainWindow::onMessageReceived(const QString &message)
{
    int dataType = 0;
    QString jsonString = message;
    jsonString.remove("<N>").remove("</N>");                // 提取 JSON 字符串（去掉 <N> 和 </N> 标签）
    QByteArray jsonData = jsonString.toUtf8();              // 将字符串转换为 QByteArray
    QString tempString;
    QJsonDocument doc = QJsonDocument::fromJson(jsonData);  // 使用 QByteArray 创建 QJsonDocument
    // 检查 JSON 是否有效
    if (doc.isNull()) {
        qDebug() << "Invalid JSON data";
        return;
    }
    // 从 QJsonDocument 中获取 QJsonObject
    QJsonObject jsonObj = doc.object();
    if (jsonObj.contains("Class"))
    {
        QString classString = jsonObj["Class"].toString();
        if(classString == "011")                        /* 瞬时声级数据 */
        {
            if (jsonObj.contains("LAFp")){
                tempString = jsonObj["LAFp"].toString();
                myParm.aihua_realData.LAF = tempString.toFloat();
                double LAFp = jsonObj["LAFp"].toString().toDouble();
                if(LAFp > 40)
                {
                    ui->LAF_Dlabel->setStyleSheet("color: rgb(250, 112, 112); background-color: rgb(221, 247, 221);");
                }
                else
                {
                    ui->LAF_Dlabel->setStyleSheet("color: rgb(117, 80, 123); background-color: rgb(221, 247, 221);");
                }
                ui->LAF_label->setText(tempString + "dB");
                ui->LAF_Dlabel->setText(tempString + "dB");
            }
            if (jsonObj.contains("LASp")){
                tempString = jsonObj["LASp"].toString();
                myParm.aihua_realData.LAS = tempString.toFloat();
                ui->LAS_label->setText(tempString + "dB");
            }
            if (jsonObj.contains("LAIp")){
                tempString = jsonObj["LAIp"].toString();
                myParm.aihua_realData.LAI = tempString.toFloat();
                ui->LAI_label->setText(tempString + "dB");
            }
            if (jsonObj.contains("LCFp")){
                tempString = jsonObj["LCFp"].toString();
                myParm.aihua_realData.LCF = tempString.toFloat();
                ui->LCF_label->setText(tempString + "dB");
            }
            if (jsonObj.contains("LCSp")){
                tempString = jsonObj["LCSp"].toString();
                myParm.aihua_realData.LCS = tempString.toFloat();
                ui->LCS_label->setText(tempString + "dB");
            }
            if (jsonObj.contains("LCIp")){
                tempString = jsonObj["LCIp"].toString();
                myParm.aihua_realData.LCI = tempString.toFloat();
                ui->LCI_label->setText(tempString + "dB");
            }
            if (jsonObj.contains("LZFp")){
                tempString = jsonObj["LZFp"].toString();
                myParm.aihua_realData.LZF = tempString.toFloat();
                ui->LZF_label->setText(tempString + "dB");
            }
            if (jsonObj.contains("LZSp")){
                tempString = jsonObj["LZSp"].toString();
                myParm.aihua_realData.LZS = tempString.toFloat();
                ui->LZS_label->setText(tempString + "dB");
            }
            if (jsonObj.contains("LZIp")){
                tempString = jsonObj["LZIp"].toString();
                myParm.aihua_realData.LZI = tempString.toFloat();
                ui->LZI_label->setText(tempString + "dB");
            }
            if (jsonObj.contains("LAeq1s")){
                tempString = jsonObj["LAeq1s"].toString();
                myParm.aihua_realData.LAeq1s = tempString.toFloat();
                ui->LAEQ_label->setText(tempString + "dB");
            }
            if (jsonObj.contains("LCeq1s")){
                tempString = jsonObj["LCeq1s"].toString();
                myParm.aihua_realData.LCeq1s = tempString.toFloat();
                ui->LCEQ_label->setText(tempString + "dB");
            }
            if (jsonObj.contains("LZeq1s")){
                tempString = jsonObj["LZeq1s"].toString();
                myParm.aihua_realData.LZeq1s = tempString.toFloat();

                ui->LZEQ_label->setText(tempString + "dB");
            }
            if (jsonObj.contains("DateTime")){
                QDateTime dateTime = QDateTime::fromString(jsonObj["DateTime"].toString(), "yyyyMMddhhmmss");
                myParm.aihua_realData.nTimeStep = dateTime.toString("yyyy/MM/dd hh:mm:ss");
            }
            myParm.insertHistory_Sql(HISTORY_REAL);
        }
        else if(classString == "010")                   /* 倍频程数据 */
        {
            // 提取 "Data" 字段
            QString dataStr = jsonObj["Data"].toString();
            QString dataAczStr = jsonObj["DataAcz"].toString();
            // 将 Data 字段的字符串按照 '*' 分割成一个列表
            QStringList dataList = dataStr.split("*");
            QStringList dataAczList = dataAczStr.split("*");
            int index = 0;
            // 提取 dataType 字段
            if (jsonObj.contains("dataType")) {
                dataType = jsonObj.value("dataType").toInt();
            }
            if (jsonObj.contains("DateTime")){
                QDateTime dateTime = QDateTime::fromString(jsonObj["DateTime"].toString(), "yyyyMMddhhmmss");
                myParm.aihua_OctaveData.nTimeStep = dateTime.toString("yyyy/MM/dd hh:mm:ss");
            }
            if (dataType == 12)  // 填充1/1倍频程
            {
                for (int col = 0; col < 3; ++col) {
                    if ((index < dataAczList.size())&&(index < 3))
                    {
                        tempString = dataList.at(index);
                        myParm.aihua_OctaveData.dataAcz[index] = tempString.toFloat();
                        QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                        item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                        ui->tableWidget_1->setItem(5, col, item);  // 将每个数据项填入表格的对应位置
                        ++index;
                    }
                }
                index = 0;
                for (int row = 0; row < 2; ++row) {
                    for (int col = 0; col < 7; ++col) {
                        if ((index < dataList.size())&&(index < 12))
                        {
                            tempString = dataList.at(index);
                            myParm.aihua_OctaveData.dataHz_1[index] = tempString.toFloat();
                            QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                            item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                            ui->tableWidget_1->setItem(row*2+1, col, item);  // 将每个数据项填入表格的对应位置
                            ++index;
                        }
                    }
                }
                myParm.insertHistory_Sql(HISTORY_OCTAVE1);
            }
            else if (dataType == 13) // 填充1/3倍频程
            {
                for (int col = 0; col < 3; ++col) {
                    if ((index < dataAczList.size())&&(index < 3))
                    {
                        tempString = dataList.at(index);
                        myParm.aihua_OctaveData.dataAcz[index] = tempString.toFloat();
                        QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                        item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                        ui->tableWidget_2->setItem(11, col+2, item);  // 将每个数据项填入表格的对应位置
                        ++index;
                    }
                }
                index = 0;
                for (int row = 0; row < 6; ++row) {
                    for (int col = 0; col < 7; ++col) {
                        if ((index < dataList.size())&&(index < 37))
                        {
                            tempString = dataList.at(index);
                            myParm.aihua_OctaveData.dataHz_3[index] = tempString.toFloat();
                            QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                            item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                            ui->tableWidget_2->setItem(row*2+1, col, item);  // 将每个数据项填入表格的对应位置
                            ++index;
                        }
                    }
                }
                myParm.insertHistory_Sql(HISTORY_OCTAVE3);
            }
        }
        else if(classString == "126")                   /* 声级统计数据 */
        {
            QTableWidget* tableWidget_new;
            if (jsonObj.contains("dataType")) {
                dataType = jsonObj.value("dataType").toInt();
            }
            if (jsonObj.contains("DateTime"))
            {
                QDateTime dateTime = QDateTime::fromString(jsonObj["DateTime"].toString(), "yyyyMMddhhmmss");
                myParm.aihua_statisData.nTimeStep = dateTime.toString("yyyy/MM/dd hh:mm:ss");
            }
            if(dataType == -1){
                tableWidget_new = ui->tableWidget_m;
            }
            else if(dataType == 1){
                tableWidget_new = ui->tableWidget_h;
            }
            else if(dataType == 2){
                tableWidget_new = ui->tableWidget_d;
            }
            if (jsonObj.contains("base")){
                QString baseString = jsonObj.value("base").toString();
                // 解析data中的JSON字符串
                QJsonDocument baseDoc = QJsonDocument::fromJson(baseString.toUtf8());
                if (baseDoc.isNull()) {
                    qDebug() << "Invalid JSON in base field.";
                    return ;
                }
                QJsonObject baseObj = baseDoc.object();
                if (baseObj.contains("weighting"))
                {
                    QString weighting = baseObj.value("weighting").toString();
                    ui->Mode_Lab->setText("积分模式：" + weighting);
                }
            }
            if (jsonObj.contains("data")){
                QString dataString = jsonObj.value("data").toString();
                // 解析data中的JSON字符串
                QJsonDocument dataDoc = QJsonDocument::fromJson(dataString.toUtf8());
                if (dataDoc.isNull()) {
                    qDebug() << "Invalid JSON in data field.";
                    return ;
                }
                QJsonObject dataObj = dataDoc.object();
                if (dataObj.contains("L5"))
                {
                    tempString = dataObj["L5"].toString();
                    myParm.aihua_statisData.L5 = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 0, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("L10"))
                {
                    tempString = dataObj["L10"].toString();
                    myParm.aihua_statisData.L10  = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 1, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("L50"))
                {
                    tempString = dataObj["L50"].toString();
                    myParm.aihua_statisData.L50 = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 2, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("L90"))
                {
                    tempString = dataObj["L90"].toString();
                    myParm.aihua_statisData.L90 = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 3, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("L95"))
                {
                    tempString = dataObj["L95"].toString();
                    myParm.aihua_statisData.L95 = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 4, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Leq,T"))
                {
                    tempString = dataObj["Leq,T"].toString();
                    myParm.aihua_statisData.Leq = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 5, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("SD"))
                {
                    tempString = jsonObj["SD"].toString();
                    myParm.aihua_statisData.SD = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 0, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Lmax"))
                {
                    tempString = dataObj["Lmax"].toString();
                    myParm.aihua_statisData.Lmax = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 1, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Lmin"))
                {
                    tempString = dataObj["Lmin"].toString();
                    myParm.aihua_statisData.Lmin = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 2, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("SEL"))
                {
                    tempString = dataObj["SEL"].toString();
                    myParm.aihua_statisData.SEL = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 3, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Ldmax"))
                {
                    tempString = dataObj["Ldmax"].toString();
                    myParm.aihua_statisData.Ldmax = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 4, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Ldmin"))
                {
                    tempString = dataObj["Ldmin"].toString();
                    myParm.aihua_statisData.Ldmin = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 5, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Lnmax"))
                {
                    tempString = dataObj["Lnmax"].toString();
                    myParm.aihua_statisData.Lnmax = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(5, 0, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Lnmin"))
                {
                    tempString = dataObj["Lnmin"].toString();
                    myParm.aihua_statisData.Lnmin = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(5, 1, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Ld"))
                {
                    tempString = dataObj["Ld"].toString();
                    myParm.aihua_statisData.Ld = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(5, 2, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Ldn"))
                {
                    tempString = dataObj["Ldn"].toString();
                    myParm.aihua_statisData.Ldn = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(5, 3, item);   // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Ln"))
                {
                    tempString = dataObj["Ln"].toString();
                    myParm.aihua_statisData.Ln = tempString.toFloat();
                    QTableWidgetItem *item = new QTableWidgetItem(tempString + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(5, 4, item);   // 将每个数据项填入表格的对应位置
                }
            }
            if(dataType == -1){
                myParm.insertHistory_Sql(HISTORY_MIN);
            }
            else if(dataType == 1){
                myParm.insertHistory_Sql(HISTORY_HOUR);
            }
            else if(dataType == 2){
                myParm.insertHistory_Sql(HISTORY_DAY);
            }
            qDebug() << message;
        }
        else if(classString == "144")
        {
            qDebug() << message;
            QTableWidget* tableWidget_new;
            if (jsonObj.contains("dataType")) {
                dataType = jsonObj.value("dataType").toInt();
            }
            if(dataType == -1){
                tableWidget_new = ui->tableWidget_m;
            }
            else if(dataType == 1){
                tableWidget_new = ui->tableWidget_h;
            }
            else if(dataType == 2){
                tableWidget_new = ui->tableWidget_d;
            }

            if (!jsonObj.contains("JsonValues") || !jsonObj["JsonValues"].isArray())
            {
                qWarning() << "JsonValues array not found.";
                return;
            }
            QJsonArray jsonValuesArray = jsonObj["JsonValues"].toArray();
            if (jsonValuesArray.isEmpty())
            {
                qWarning() << "JsonValues array is empty.";
                return;
            }
             QJsonObject jsonValuesObj = jsonValuesArray[0].toObject();

            if (jsonValuesObj.contains("base")){
                QString baseString = jsonValuesObj.value("base").toString();
                // 解析data中的JSON字符串
                QJsonDocument baseDoc = QJsonDocument::fromJson(baseString.toUtf8());
                if (baseDoc.isNull()) {
                    qDebug() << "Invalid JSON in base field.";
                    return ;
                }
                QJsonObject baseObj = baseDoc.object();
                if (baseObj.contains("weighting"))
                {
                    QString weighting = baseObj.value("weighting").toString();
                    ui->Mode_Lab->setText("积分模式：" + weighting);
                }
            }
            if (jsonValuesObj.contains("data")){
                QString dataString = jsonValuesObj.value("data").toString();
                // 解析data中的JSON字符串
                QJsonDocument dataDoc = QJsonDocument::fromJson(dataString.toUtf8());
                if (dataDoc.isNull()) {
                    qDebug() << "Invalid JSON in data field.";
                    return ;
                }
                QJsonObject dataObj = dataDoc.object();
                QString tempValue;
                if (dataObj.contains("L5"))
                {
                    tempValue = dataObj.value("L5").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 0, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("L10"))
                {
                    tempValue = dataObj.value("L10").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 1, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("L50"))
                {
                    tempValue = dataObj.value("L50").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 2, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("L90"))
                {
                    tempValue = dataObj.value("L90").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 3, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("L95"))
                {
                    tempValue = dataObj.value("L95").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 4, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Leq,T"))
                {
                    tempValue = dataObj.value("Leq,T").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(1, 5, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("SD"))
                {
                    tempValue = dataObj.value("SD").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 0, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Lmax"))
                {
                    tempValue = dataObj.value("Lmax").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 1, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Lmin"))
                {
                    tempValue = dataObj.value("Lmin").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 2, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("SEL"))
                {
                    tempValue = dataObj.value("SEL").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 3, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Ldmax"))
                {
                    tempValue = dataObj.value("Ldmax").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 4, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Ldmin"))
                {
                    tempValue = dataObj.value("Ldmin").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(3, 5, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Lnmax"))
                {
                    tempValue = dataObj.value("Lnmax").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(5, 0, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Lnmin"))
                {
                    tempValue = dataObj.value("Lnmin").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(5, 1, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Ld"))
                {
                    tempValue = dataObj.value("Ld").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(5, 2, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Ldn"))
                {
                    tempValue = dataObj.value("Ldn").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(5, 3, item);  // 将每个数据项填入表格的对应位置
                }
                if (dataObj.contains("Ln"))
                {
                    tempValue = dataObj.value("Ln").toString();
                    QTableWidgetItem *item = new QTableWidgetItem(tempValue + "dB");
                    item->setTextAlignment(Qt::AlignCenter);// 将数据居中显示
                    tableWidget_new->setItem(5, 4, item);  // 将每个数据项填入表格的对应位置
                }
            }
        }
        else if(classString == "001")
        {

        }
        else
        {
            qDebug() << message;
        }
    }
}
/*
 * @功	能	设置爱华声级器时间
 * */
void MainWindow::set_currentTimeToMQTT()
{
    // 获取当前时间
    QDateTime currentTime = QDateTime::currentDateTime();
    // 将当前时间格式化为字符串，精确到毫秒
    QString formattedTime = currentTime.toString("yyyyMMddHHmmsszzz");
    QString systemTime = currentTime.toString("yyyyMMddHHmmss");

    QString topic = "AWA6292O/914594/reply/";
    // 创建 JSON 数据
    QJsonObject jsonObject;
    jsonObject["Class"] = "121";
    jsonObject["Flag"] = formattedTime;
    jsonObject["DeviceAWAID"] = "914594";
    jsonObject["SystemTime"] = systemTime;

    mqttClient->publishToTopic(topic, jsonObject);
}

/* ==========================================平台报文内容打包======================================== */
/*
 * @功	能 平台报文内容打包
 * */
QString MainWindow::contentPack(int cn,int type)
{
    QString content;
    content.clear();
    switch(cn) {
    case 2011 : content = realDataUploadPack(); break;
    case 2031 : content = dayDataUploadPack(); break;
    case 2051 : content = minuteDataUploadPack(type); break;
    case 2061 : content = hourDataUploadPack(); break;
    }
    return content;
}
/*
 * @功	能 实时数据上报打包(2011)
 * */
QString MainWindow::realDataUploadPack()
{
    QString content;
    content.clear();
    // 获取当前时间
    QDateTime currentTime = QDateTime::currentDateTime();
    // 将当前时间格式化为字符串，精确到秒
    QString timestamp = currentTime.toString("yyyyMMddHHmmss");

    content = QString("DataTime=%1").arg(timestamp);
    content.append(";");
    content.append(QString("LA-Rtd=%1;Leq-Rtd=%2;Data-Flag=N&&").arg(myParm.aihua_realData.LAF).arg(myParm.aihua_realData.LAeq1s));

    return content;
}
/*
 * @功	能 日数据上报打包(2031)
 * */
QString MainWindow::dayDataUploadPack()
{
    QString content;
    content.clear();
    // 获取当前时间
    QDateTime currentTime = QDateTime::currentDateTime();
    // 将当前时间格式化为字符串，精确到秒
    QString timestamp = currentTime.toString("yyyyMMddHHmmss");

    content = QString("DataTime=%1").arg(timestamp);
    content.append(";");
    content.append(QString("LA-Rtd=%1;Leq-Rtd=%2;Data-Flag=N&&").arg(myParm.aihua_realData.LAF).arg(myParm.aihua_realData.LAeq1s));

    return content;
}

QString MainWindow::minuteDataUploadPack(int type)
{

}
/*
 * @功	能 小时数据上报打包(2061)
 * */
QString MainWindow::hourDataUploadPack()
{

}
/*
 * @功	能 连接到服务器
 * */
void MainWindow::onConnected()
{
    QString topic = ui->topicEdit->text();
    ui->connectBtn->setDisabled(true);      //按钮置灰
    ui->connectBtn->setText("服务器已连接");
    qDebug() << "Connected to broker successfully.";

    if (topic.isEmpty())
    {
        qCritical() << "Topic cannot be empty!";
        return;
    }
    // 连接成功后订阅主题
    mqttClient->subscribeToTopic(topic);
}

void MainWindow::disConnected()
{
    ui->connectBtn->setDisabled(false);      //按钮置灰
    ui->connectBtn->setText("连接服务器");
    qDebug() << "Disconnected to MQTT broker.";
}
/*
 * @功	能 静电激励
 * */
void MainWindow::electricalCail()
{
    // 获取当前时间
    QDateTime currentTime = QDateTime::currentDateTime();
    // 将当前时间格式化为字符串，精确到毫秒
    QString formattedTime = currentTime.toString("yyyyMMddHHmmsszzz");

    QString topic = "AWA6292O/914594/reply/";
    // 创建 JSON 数据
    QJsonObject jsonObject;
    jsonObject["Class"] = "401";
    jsonObject["Flag"] = formattedTime;
    jsonObject["DeviceAWAID"] = "914594";
    jsonObject["Voltage"] = 165;
    jsonObject["Frequency"] = 100;

    mqttClient->publishToTopic(topic, jsonObject);
}
/*
 * @功	能 超标频谱
 * */
void MainWindow::frequencySpectrum()//超标频谱
{
    // 获取当前时间
    QDateTime currentTime = QDateTime::currentDateTime();
    // 将当前时间格式化为字符串，精确到毫秒
    QString formattedTime = currentTime.toString("yyyyMMddHHmmsszzz");

    QString topic = "AWA6292O/914594/reply/";
    // 创建 JSON 数据
    QJsonObject jsonObject;
    jsonObject["Class"] = "316";
    jsonObject["Flag"] = formattedTime;
    jsonObject["DeviceAWAID"] = "914594";
    jsonObject["AnalysisMode"] = setPage->freq1Spectrum.AnalysisMode;
    jsonObject["AnalysisIndex"] = setPage->freq1Spectrum.AnalysisIndex;
    jsonObject["DayStdValue"] = setPage->freq1Spectrum.DayStdValue;
    jsonObject["NightStdValue"] = setPage->freq1Spectrum.NightStdValue;
    jsonObject["OnTime"] = setPage->freq1Spectrum.OnTime;
    jsonObject["AnalysisTime"] = setPage->freq1Spectrum.AnalysisTime;
    jsonObject["StdOpen"] = setPage->freq1Spectrum.StdOpen;

    mqttClient->publishToTopic(topic, jsonObject);

    QJsonObject jsonObject1;
    jsonObject1["Class"] = "316";
    jsonObject1["Flag"] = formattedTime;
    jsonObject1["DeviceAWAID"] = "914594";
    jsonObject1["AnalysisMode"] = setPage->freq3Spectrum.AnalysisMode;
    jsonObject1["AnalysisIndex"] = setPage->freq3Spectrum.AnalysisIndex;
    jsonObject1["DayStdValue"] = setPage->freq3Spectrum.DayStdValue;
    jsonObject1["NightStdValue"] = setPage->freq3Spectrum.NightStdValue;
    jsonObject1["OnTime"] = setPage->freq3Spectrum.OnTime;
    jsonObject1["AnalysisTime"] = setPage->freq3Spectrum.AnalysisTime;
    jsonObject1["StdOpen"] = setPage->freq3Spectrum.StdOpen;

    mqttClient->publishToTopic(topic, jsonObject1);
}
/*
 * @功	能 界面切换按钮使能
 * */
void MainWindow::pageState(int page_close, int page_show)
{
    if(MainPage == page_show){
        this->show();
        ui->MainBtn->setEnabled(false);  // 不启用按钮
        ui->MainBtn->setStyleSheet("QPushButton { color: red; }");
    }
    else if(HisPage == page_show){
        hisPage->show();
        emit setHistoryWindowStyle(false);// 不启用按钮
    }
    else if(OpsPage == page_show){
        opsPage->show();
        emit setOpsWindowStyle(false);// 不启用按钮
    }
    else if(SetPage == page_show){
        setPage->show();
        emit setSetWindowStyle(false);// 不启用按钮
    }
//    QThread::msleep(500);
    if(MainPage == page_close){
        ui->MainBtn->setEnabled(true);  // 启用按钮
        this->hide();
    }
    else if(HisPage == page_close){
        emit setHistoryWindowStyle(true); // 启用按钮
        hisPage->hide();
    }
    else if(OpsPage == page_close){
        emit setOpsWindowStyle(true); // 启用按钮
        opsPage->hide();
    }
    else if(SetPage == page_close){
        emit setSetWindowStyle(true); // 启用按钮
        setPage->hide();
    }
}
/*
 * @功	能 点击连接服务器并订阅主题
 * */
void MainWindow::on_connectBtn_clicked()
{
    QString host = ui->serverHostEdit->text();
    int port = ui->serverPortEdit->text().toInt();
    QString username = ui->usernameEdit->text();
    QString password = ui->passwordEdit->text();
    // 连接到MQTT broker并订阅主题
    if(ui->connectBtn->text() == "连接服务器")
    {
        if (host.isEmpty())
        {
            qCritical() << "Host cannot be empty!";
            return;
        }
        mqttClient->connectToBroker(host, port, username, password);  // 使用提供的用户名和密码连接
    }
}
/*
 * @功	能 界面切换
 * */
void MainWindow::on_HistoryBtn_clicked()
{
   pageState(MainPage, HisPage);
}
/*
 * @功	能 界面切换
 * */
void MainWindow::on_OpsBtn_clicked()
{
    pageState(MainPage, OpsPage);
}
/*
 * @功	能 界面切换
 * */
void MainWindow::on_SetBtn_clicked()
{
    pageState(MainPage, SetPage);
}
/*
 * @功	能 创建定时器
 * */
void MainWindow::on_pushButton_clicked()
{
    // 获取当前时间
    QDateTime currentTime = QDateTime::currentDateTime();
    // 将当前时间格式化为字符串，精确到毫秒
    QString curTime = currentTime.toString("yyyyMMddHHmmss");
    qDebug() << "curTime: " << curTime;

    // 设置一个 120 秒的定时器
    QTimer::singleShot(120000, this, &MainWindow::sendDelayedSignal);
}
/*
 * @功	能 解析声纹识别结果
 * */
void MainWindow::jsonResponseReceived(const QJsonObject &json)
{
    QJsonArray dataArray = json["data"].toArray();

    for(const QJsonValue &value : dataArray)
    {
        QJsonObject itemObj = value.toObject();
        //提取name
        QString name = itemObj["name"].toString();
        if((name == "雨")||(name == "倾盆大雨")||(name == "水滴声"))
        {

        }else if(name == "风")
        {

        }else if(name == "雷暴")
        {

        }else if(name == "鸟儿的鸣叫")
        {

        }else if(name == "青蛙")
        {

        }else if(name == "狗")
        {

        }else if((name == "昆虫")||(name == "蟋蟀"))
        {

        }else if(name == "海浪")
        {

        }else if((name == "冲马桶")||(name == "噼啪作响的火"))
        {

        }else if((name == "公鸡")||(name == "猪")||(name == "牛")
                ||(name == "猫")||(name == "母鸡")||(name == "绵羊")
                ||(name == "乌鸦"))
        {

        }else if(name == "汽车喇叭声")
        {

        }else if(name == "吸尘器声")
        {

        }else if((name == "直升机声")||(name == "引擎声")||(name == "火车声")
                 ||(name == "洗衣机声")||(name == "风机声"))
        {

        }else if((name == "手锯声")||(name == "电锯声"))
        {

        }else if((name == "敲门声")||(name == "鼠标点击声")||(name == "键盘打字声")
                 ||(name == "门吱吱作响声"))
        {

        }else if((name == "哭泣的婴儿")||(name == "打喷嚏")||(name == "拍手")
                 ||(name == "呼吸声")||(name == "咳嗽声")||(name == "脚步声")
                 ||(name == "笑声")||(name == "刷牙声")||(name == "打鼾声")
                 ||(name == "小口喝水声"))
        {

        }else//其他
        {

        }
        qDebug() << "name:" << name;
    }
}
/*
 * @功	能 接受DTU数据(485)（气象六参）
 * */
void MainWindow::RxTcpto485Data(const QByteArray &data)
{
    static int rxCount = 0;
    int size = data.size();
    QVector<uint8_t> u8Array;

    for (int i = 0; i < size; i++) {
        // 获取两个字节，组合成一个 uint16_t
        uint8_t value = static_cast<uint8_t>(data[i]);
        u8Array.append(value);
    }
    if((u8Array[0] == 0xFF)&&(u8Array[1] == 0x03))
    {
        QDateTime currentTime = QDateTime::currentDateTime();
        myParm.weather_realData.nTimeStep = currentTime.toString("yyyy/MM/dd hh:mm:ss");
        myParm.weather_realData.temperature = (u8Array[3]*256 +u8Array[4])/100.0f - 40.0f;
        myParm.weather_realData.humidity = (u8Array[5]*256 +u8Array[6])/100.0f;
        myParm.weather_realData.air_P = (u8Array[7]*256 +u8Array[8])/10.0f;
        myParm.weather_realData.windSpeed = (u8Array[9]*256 +u8Array[10])/100.0f;
        myParm.weather_realData.windDirection = (u8Array[11]*256 +u8Array[12])/10.0f;
        myParm.weather_realData.rainFall = (u8Array[13]*256 +u8Array[14])/10.0f;
        ui->LabTempVal->setText(QString::number(myParm.weather_realData.temperature, 'f', 2) + "℃");
        ui->LabHumiVal->setText(QString::number(myParm.weather_realData.humidity, 'f', 2) + "%RH");
        ui->LabAirVal->setText(QString::number(myParm.weather_realData.air_P, 'f', 2) + "hPa");
        ui->LabSpeedVal->setText(QString::number(myParm.weather_realData.windSpeed, 'f', 2) + "m/s");
        ui->LabDirVal->setText(QString::number(myParm.weather_realData.windDirection, 'f', 2) + "°");
        ui->LabFallVal->setText(QString::number(myParm.weather_realData.rainFall, 'f', 2) + "mm");
        rxCount++;
        if(rxCount >=60)
        {
            rxCount = 0;
            myParm.insertHistory_Sql(HISTORY_WEATHER);
        }
    }
}
/*
 * @功	能 接受DTU(232)
 * */
void MainWindow::RxTcpto232Data(const QByteArray &data)
{
    qDebug() << "232RX data:" << data;
}
/*
 * @功	能 发送获取的视频区间、查询视频
 * */
void MainWindow::sendDelayedSignal(void)
{
    // 获取当前时间
    QDateTime currentTime = QDateTime::currentDateTime();
    currentTime = currentTime.addSecs(-125);
    // 将当前时间格式化为字符串，精确到毫秒
    QString startTime = currentTime.toString("yyyyMMddHHmmss");

    // 在当前时间上-指定的秒数
    currentTime = currentTime.addSecs(10);
    QString endTime = currentTime.toString("yyyyMMddHHmmss");

    qDebug() << "startTime: " << startTime;
    qDebug() << "endTime: " << endTime;

    emit startRecording(startTime, endTime);
}
