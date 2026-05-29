#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    setWindowTitle("串口调试助手");

    serialPort = new QSerialPort(this);
    connect(serialPort, &QSerialPort::readyRead, this, &Widget::serialPortRead);

    // Initialize SQLite database
    db = QSqlDatabase::addDatabase("QSQLITE");
    QString filePath = QCoreApplication::applicationDirPath() + "/DataBase.db";
    db.setDatabaseName(filePath);
    db.open();

    // Create table if not exists
    QSqlQuery initQuery(db);
    initQuery.exec("CREATE TABLE IF NOT EXISTS MYDATA ("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                   "data TEXT)");

    qry = QSqlQuery(db);
}

void Widget::serialPortRead()
{
    QByteArray recBuf = serialPort->readAll();
    ui->textBrowser->insertPlainText(recBuf);

    QString dataToInsert = QString::fromUtf8(recBuf);
    if (db.isOpen()) {
        QSqlQuery insertQuery(db);
        insertQuery.prepare("INSERT INTO MYDATA (data) VALUES (:data)");
        insertQuery.bindValue(":data", dataToInsert);
        if (!insertQuery.exec()) {
            qDebug() << insertQuery.lastError().text();
        }
    }
}


Widget::~Widget()
{
    serialPort->close();
    db.close();
    delete ui;
}

void Widget::on_pushButton_openSerial_clicked()
{
    // Map baud rate from combo box text
    QMap<QString, QSerialPort::BaudRate> baudMap = {
        {"9600", QSerialPort::Baud9600},
        {"19200", QSerialPort::Baud19200},
        {"38400", QSerialPort::Baud38400},
        {"115200", QSerialPort::Baud115200}
    };

    QMap<QString, QSerialPort::DataBits> dataBitsMap = {
        {"5", QSerialPort::Data5},
        {"6", QSerialPort::Data6},
        {"7", QSerialPort::Data7},
        {"8", QSerialPort::Data8}
    };

    QMap<QString, QSerialPort::StopBits> stopBitsMap = {
        {"1", QSerialPort::OneStop},
        {"1.5", QSerialPort::OneAndHalfStop},
        {"2", QSerialPort::TwoStop}
    };

    QMap<QString, QSerialPort::Parity> parityMap = {
        {"无", QSerialPort::NoParity},
        {"奇校验", QSerialPort::OddParity},
        {"偶校验", QSerialPort::EvenParity}
    };

    serialPort->setBaudRate(baudMap.value(ui->comboBox_baud->currentText(), QSerialPort::Baud9600));
    serialPort->setDataBits(dataBitsMap.value(ui->comboBox_dataBit->currentText(), QSerialPort::Data8));
    serialPort->setStopBits(stopBitsMap.value(ui->comboBox_stopBit->currentText(), QSerialPort::OneStop));
    serialPort->setParity(parityMap.value(ui->comboBox_parity->currentText(), QSerialPort::NoParity));

    QString spTxt = ui->comboBox_serialName->currentText().section(':', 0, 0);
    serialPort->setPortName(spTxt);

    if (ui->pushButton_openSerial->text() == "打开串口") {
        if (serialPort->open(QIODevice::ReadWrite)) {
            ui->pushButton_openSerial->setText("关闭串口");
        } else {
            QMessageBox::critical(this, "错误提示", "串口打开失败！");
        }
    } else {
        serialPort->close();
        ui->pushButton_openSerial->setText("打开串口");
    }
}

void Widget::on_pushButton_searchSerial_clicked()
{
    ui->comboBox_serialName->clear();
    QStringList serialPortName;
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        serialPortName << info.portName() + ": " + info.description();
    }
    ui->comboBox_serialName->addItems(serialPortName);
}

void Widget::on_pushButton_send_clicked()
{
    QByteArray sendData = QByteArray::fromHex(ui->lineEdit->text().toUtf8());
    if (sendData.isEmpty()) {
        sendData = ui->lineEdit->text().toUtf8();
    }
    if (serialPort->write(sendData) == -1) {
        ui->textBrowser->insertPlainText("发送失败！");
    }
}

void Widget::on_tabWidget_currentChanged(int index)
{
    if (index == 1 && ui->data->layout() == nullptr) {
        QList<int> id;
        QList<int> recvData;
        if (db.isOpen()) {
            QSqlQuery chartQuery(db);
            if (chartQuery.exec("SELECT * FROM MYDATA")) {
                while (chartQuery.next()) {
                    id.append(chartQuery.value(0).toInt());
                    recvData.append(chartQuery.value(1).toString().length());
                }
            }
        }
        QtCharts::QLineSeries *series = new QtCharts::QLineSeries();
        for (int i = 0; i < id.count(); ++i) {
            series->append(id.at(i), recvData.at(i));
        }
        series->setName("Data Length");
        QtCharts::QChart *chart = new QtCharts::QChart();
        chart->addSeries(series);
        chart->createDefaultAxes();
        chart->setTitle("Serial Data Statistics");

        QtCharts::QChartView *chartView = new QtCharts::QChartView(chart);
        chartView->setRenderHint(QPainter::Antialiasing);
        QGridLayout *layout = new QGridLayout(ui->data);
        layout->addWidget(chartView);
        ui->data->setLayout(layout);
    }
}
