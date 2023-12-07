#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    setWindowTitle("串口调试助手");
    serialPort = new QSerialPort(this);
    connect(serialPort, SIGNAL(readyRead()), this, SLOT(serialPortRead()));
    db = QSqlDatabase::addDatabase("QSQLITE");
    QString filePath = QDir::currentPath() + "/DataBase.db";
    db.setDatabaseName(filePath);
    qry = QSqlQuery(db);
}

void Widget::serialPortRead(){
    QByteArray recBuf;
    recBuf = serialPort->readAll();
    ui->textBrowser->insertPlainText(recBuf);
    QString dataToInsert = QString::fromUtf8(recBuf);
    if(db.open()){
        if(!qry.exec(QString("INSERT INTO MYDATA (data) VALUES ('%1')").arg(dataToInsert))){
            qDebug() << qry.lastError().text();
        }
    }

}


Widget::~Widget()
{
    delete ui;
}


void Widget::on_pushButton_openSerial_clicked()
{
    QSerialPort::BaudRate baudRate;
    QSerialPort::DataBits dataBits;
    QSerialPort::StopBits stopBits;
    QSerialPort::Parity   checkBits;

    if(ui->comboBox_baud->currentText() == "9600"){
        baudRate = QSerialPort::Baud9600;
    }else if(ui->comboBox_baud->currentText() == "38400"){
        baudRate = QSerialPort::Baud38400;
    }else if(ui->comboBox_baud->currentText() == "115200"){
        baudRate = QSerialPort::Baud115200;
    }

    if(ui->comboBox_dataBit->currentText() == "5"){
        dataBits = QSerialPort::Data5;
    }else if(ui->comboBox_dataBit->currentText() == "6"){
        dataBits = QSerialPort::Data6;
    }else if(ui->comboBox_dataBit->currentText() == "7"){
        dataBits = QSerialPort::Data7;
    }else if(ui->comboBox_dataBit->currentText() == "8"){
        dataBits = QSerialPort::Data8;
    }

    if(ui->comboBox_stopBit->currentText() == "1"){
        stopBits = QSerialPort::OneStop;
    }else if(ui->comboBox_stopBit->currentText() == "1.5"){
        stopBits = QSerialPort::OneAndHalfStop;
    }else if(ui->comboBox_stopBit->currentText() == "2"){
        stopBits = QSerialPort::TwoStop;
    }

    if(ui->comboBox_parity->currentText() == "无"){
        checkBits = QSerialPort::NoParity;
    }else if(ui->comboBox_parity->currentText() == "奇校验"){
        checkBits = QSerialPort::OddParity;
    }else if(ui->comboBox_parity->currentText() == "偶校验"){
        checkBits = QSerialPort::EvenParity;
    }

    serialPort->setBaudRate(baudRate);
    serialPort->setDataBits(dataBits);
    serialPort->setStopBits(stopBits);
    serialPort->setParity(checkBits);

    QString spTxt = ui->comboBox_serialName->currentText();
    spTxt = spTxt.section(':', 0, 0);
    serialPort->setPortName(spTxt);

    if(ui->pushButton_openSerial->text() == "打开串口"){
        if(serialPort->open(QIODevice::ReadWrite) == true){
            ui->pushButton_openSerial->setText("关闭串口");
        }else{
            QMessageBox::critical(this, "错误提示", "串口打开失败！");
        }
    }else{
        serialPort->close();
        ui->pushButton_openSerial->setText("打开串口");
    }
}

void Widget::on_pushButton_searchSerial_clicked()
{
    ui->comboBox_serialName->clear();
    QStringList serialPortName;
    foreach(const QSerialPortInfo &info, QSerialPortInfo::availablePorts()){
        QString serialPortInfo = info.portName() + ": " + info.description();
        serialPortName << serialPortInfo;
    }
    ui->comboBox_serialName->addItems(serialPortName);
}

void Widget::on_pushButton_send_clicked()
{
    QByteArray sendData = QByteArray::fromHex(ui->lineEdit->text().toUtf8()).data();
    if(serialPort->write(sendData) == -1){
        ui->textBrowser->insertPlainText("发送失败！");
    }
}

void Widget::on_tabWidget_currentChanged(int index)
{
    if(index == 1){
        QList<int> id;
        QList<int> data;
        if(db.open()){
            if(qry.exec("SELECT * FROM MYDATA")){
                while(qry.next()){
                    id.append(qry.value(0).toInt());
                    data.append(qry.value(1).toInt());
                }
            }else {
                QMessageBox::critical(this, "错误提示", qry.lastError().text());
            }
        }
        QtCharts::QLineSeries *series = new QtCharts::QLineSeries();
        for (int i = 0; i < id.count(); ++i) {
            series->append(id.at(i),data.at(i));
        }
        series->setName("数据");
        QtCharts::QChart *chart = new QtCharts::QChart();
        chart->addSeries(series);
        chart->createDefaultAxes();

        QtCharts::QChartView *chartView = new QtCharts::QChartView(chart);
        chartView->setRenderHint(QPainter::Antialiasing);
        QGridLayout *layout = new QGridLayout(ui->data);
        layout->addWidget(chartView);
        ui->data->setLayout(layout);
    }
}
