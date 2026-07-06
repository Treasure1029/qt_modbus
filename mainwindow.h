#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "modbus_page.h"
#include "dcpower_page.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:


    void on_pushButton_toDcpower_clicked();        // 进入可调直流电压源页面
//    void on_pushButton_toSignal_clicked();        // 进入可调信号发生器页面
    void on_pushButton_toSetting_clicked();       // 进入设置页面
private:
    Ui::MainWindow *ui;

    // 2. 定义一个长期存在的指针，用来保存提前创建好的 Modbus 页面
    Modbus_page *m_modbusPage;
    dcPower_page *m_dcpowerPage;



};
#endif // MAINWINDOW_H
