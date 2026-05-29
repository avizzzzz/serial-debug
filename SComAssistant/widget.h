#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QMessageBox>
#include <QCoreApplication>
#include <QtSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QSqlQuery>
#include <QtSql>
#include <QSqlDatabase>
#include <QMap>

#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>

#include <QGridLayout>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
private:
    Ui::Widget *ui;
    QTimer *timer;
    QSerialPort *serialPort;    //串口
    QSqlDatabase db;
    QSqlQuery qry;
private slots:
    void serialPortRead();
    void on_pushButton_openSerial_clicked();
    void on_pushButton_searchSerial_clicked();
    void on_pushButton_send_clicked();
    void on_tabWidget_currentChanged(int index);
};
#endif // WIDGET_H
