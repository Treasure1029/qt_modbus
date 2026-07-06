#include "modbus_page.h"
#include "ui_modbus_page.h"

#include <QtGlobal> // 引入 Qt 全局宏定义

#if defined(Q_PROCESSOR_ARM)
    // 如果编译器检测到是 ARM 架构（你的开发板交叉编译环境）
    #define TTY_DEVICE "/dev/ttyAS2"
#else
    // 如果是其他架构（比如你本地虚拟机的 x86/x64 环境）
    #define TTY_DEVICE "/dev/ttyUSB0"
#endif

#include <QMessageBox>
#include <QDebug>

Modbus_page::Modbus_page(QWidget *parent) :
    QDockWidget(parent),
    ui(new Ui::Modbus_page)
{
    ui->setupUi(this);

    serial = new QSerialPort(this);

    connect(serial, &QSerialPort::readyRead, this, &Modbus_page::serialPort_readyRead);

    qDebug() << "Modbus_page 页面初始化完成。";
}

Modbus_page::~Modbus_page()
{
    if (serial->isOpen()) {
        serial->close();

        qDebug() << "页面销毁，已自动关闭串口。";
    }
    delete ui;
}

void Modbus_page::on_pushButton_openTTY_clicked()
{
    if (serial->isOpen()) {
        serial->close();
        ui->pushButton_openTTY->setText(QStringLiteral("打开串口"));

        // 恢复下拉框为可选状态
        ui->comboBox_baud->setEnabled(true);
        ui->comboBox_databit->setEnabled(true);
        ui->comboBox_paritybit->setEnabled(true);
        ui->comboBox_stopbit->setEnabled(true);

        qDebug() << "用户主动关闭串口:" << TTY_DEVICE;

        return;
    }

    serial->setPortName(TTY_DEVICE);

    // 2. 设置波特率 (读取 comboBox)
    serial->setBaudRate(ui->comboBox_baud->currentText().toInt());

    // 3. 设置数据位
    int databits = ui->comboBox_databit->currentText().toInt();
    if (databits == 5) serial->setDataBits(QSerialPort::Data5);
        else if (databits == 6) serial->setDataBits(QSerialPort::Data6);
        else if (databits == 7) serial->setDataBits(QSerialPort::Data7);
        else serial->setDataBits(QSerialPort::Data8);

    // 4. 设置校验位
    QString parity = ui->comboBox_paritybit->currentText();
    if (parity == "none") serial->setParity(QSerialPort::NoParity);
    else if (parity == "odd") serial->setParity(QSerialPort::OddParity);
    else if (parity == "even") serial->setParity(QSerialPort::EvenParity);

    // 5. 设置停止位
    QString stopBits = ui->comboBox_stopbit->currentText();
    if (stopBits == "1") serial->setStopBits(QSerialPort::OneStop);
    else if (stopBits == "1.5") serial->setStopBits(QSerialPort::OneAndHalfStop);
    else if (stopBits == "2") serial->setStopBits(QSerialPort::TwoStop);

    qDebug() << "尝试打开串口:" << TTY_DEVICE
                 << " 波特率:" << serial->baudRate()
                 << " 数据位:" << databits
                 << " 校验位:" << parity
                 << " 停止位:" << stopBits;

    // 6. 尝试以读写模式打开串口
    if (serial->open(QIODevice::ReadWrite)) {

        ui->pushButton_openTTY->setText("关闭串口");
        // 串口打开后，禁用参数修改
        ui->comboBox_baud->setEnabled(false);
        ui->comboBox_databit->setEnabled(false);
        ui->comboBox_paritybit->setEnabled(false);
        ui->comboBox_stopbit->setEnabled(false);

        qDebug() << ">>> 串口打开成功！";

    } else {

        qDebug() << ">>> 串口打开失败！错误代码:" << serial->error() << " 错误信息:" << serial->errorString();

        QMessageBox::critical(this, "错误", "无法打开串口 /dev/tty\n请检查权限或硬件连接！");

    }
}

// ================== 发送数据按钮 ==================
void Modbus_page::on_pushButton_transmit_clicked()
{
    if (!serial->isOpen()) {
        qDebug() << "发送失败：串口未打开。";
        QMessageBox::warning(this, "警告", "请先打开串口！");

        return;
    }

    // 获取发送区文本并转换为字节数组发送 (默认按系统本地编码发送 ASCII)
    QString sendText = ui->plainTextEdit_txbuff->toPlainText();
    QByteArray sendData = sendText.toLocal8Bit();

    qint64 bytesWritten = serial->write(sendData);

    // 打印发送的具体内容和字节数，.toHex() 可以帮你看到真实的十六进制数据
        qDebug() << "[TX 发送] 字节数:" << bytesWritten
                 << " 文本内容:" << sendText
                 << " HEX格式:" << sendData.toHex(' ');
}

// ================== 接收数据槽函数 ==================
void Modbus_page::serialPort_readyRead()
{
    // 读取串口缓冲区的所有数据
    QByteArray readData = serial->readAll();

    // 打印接收到的具体内容，排查乱码时 HEX 数据非常管用
        qDebug() << "[RX 接收] 字节数:" << readData.size()
                 << " 文本内容:" << QString::fromLocal8Bit(readData)
                 << " HEX格式:" << readData.toHex(' ');


    // 将数据转为字符串并追加到接收窗口
    ui->textBrowser_rxbuff->insertPlainText(QString::fromLocal8Bit(readData));

    // 自动滚动到底部
    ui->textBrowser_rxbuff->moveCursor(QTextCursor::End);
}

// ================== 清除接收按钮 ==================
void Modbus_page::on_pushButton_cleanreceive_clicked()
{
    ui->textBrowser_rxbuff->clear();
    qDebug() << "接收窗口已清空。";
}

// ================== 清除发送按钮 ==================
void Modbus_page::on_pushButton_cleantransmit_clicked()
{
    ui->plainTextEdit_txbuff->clear();
    qDebug() << "发送窗口已清空。";
}


// ================== 返回主界面按钮 ==================
void Modbus_page::on_pushButton_backMain_clicked()
{
    // 1. 隐藏当前 Modbus 页面 (不是 delete，只是藏起来)
    this->hide();

    // 2. 发送信号，呼唤主界面出来
    emit backToMain();
}


