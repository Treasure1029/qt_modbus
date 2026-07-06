#include "dcpower_page.h"
#include "ui_dcpower_page.h"

dcPower_page::dcPower_page(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::dcPower_page)
{
    ui->setupUi(this);
}

dcPower_page::~dcPower_page()
{
    delete ui;
}


// ================== 返回主界面按钮 ==================
void dcPower_page::on_pushButton_backMain_clicked()
{
    // 1. 隐藏当前 Modbus 页面 (不是 delete，只是藏起来)
    this->hide();

    // 2. 发送信号，呼唤主界面出来
    emit backToMain();
}
