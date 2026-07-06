#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 1. 【核心优化】程序刚启动时，直接在后台把 Modbus 界面创建好 (但默认不 show)
    m_modbusPage = new Modbus_page();
    // 2. 牵线搭桥：当 Modbus 界面发出 "我要回主界面" 的信号时，让当前 MainWindow 执行 show() 显示出来
    connect(m_modbusPage, &Modbus_page::backToMain, this, &MainWindow::show);

    // 1. 【核心优化】程序刚启动时，直接在后台把 Modbus 界面创建好 (但默认不 show)
    m_dcpowerPage = new dcPower_page();
    // 2. 牵线搭桥：当 Modbus 界面发出 "我要回主界面" 的信号时，让当前 MainWindow 执行 show() 显示出来
    connect(m_dcpowerPage, &dcPower_page::backToMain, this, &MainWindow::show);

}




MainWindow::~MainWindow()
{
    delete m_modbusPage;
    delete ui;
}

void MainWindow::on_pushButton_toSetting_clicked()
{
    // 3. 现在的切换变成了瞬间动作，因为对象早就存在了
    m_modbusPage->show();
    this->hide();
}

void MainWindow::on_pushButton_toDcpower_clicked()
{
    // 3. 现在的切换变成了瞬间动作，因为对象早就存在了
    m_dcpowerPage->show();
    this->hide();
}

