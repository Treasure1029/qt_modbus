#ifndef MODBUS_PAGE_H
#define MODBUS_PAGE_H

#include <QDockWidget>

#include <QSerialPort>

namespace Ui {
class Modbus_page;
}

class Modbus_page : public QDockWidget
{
    Q_OBJECT

public:
    explicit Modbus_page(QWidget *parent = nullptr);
    ~Modbus_page();
signals:
    void backToMain();

public slots:
    // 自动关联 UI 按钮的槽函数 (名称必须与 UI 控件名严格匹配)
    void on_pushButton_openTTY_clicked();         // 打开/关闭串口
    void on_pushButton_transmit_clicked();        // 发送数据
    void on_pushButton_cleanreceive_clicked();    // 清除接收
    void on_pushButton_cleantransmit_clicked();   // 清除发送
    void on_pushButton_backMain_clicked();        // 返回主界面

    // 自定义的串口接收槽函数
    void serialPort_readyRead();

private:
    Ui::Modbus_page *ui;

    QSerialPort *serial;
};

#endif // MODBUS_PAGE_H
