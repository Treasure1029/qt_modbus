//#include "keypaddialog.h"
//#include "ui_keypaddialog.h"

//keypadDialog::keypadDialog(QWidget *parent) :
//    QDialog(parent),
//    ui(new Ui::keypadDialog)
//{
//    ui->setupUi(this);

//    // 【核心技巧】：将所有字符按钮的 clicked 信号连接到同一个槽函数
//    QList<QPushButton*> charButtons = {
//            ui->btn_0, ui->btn_1, ui->btn_2, ui->btn_3, ui->btn_4,
//            ui->btn_5, ui->btn_6, ui->btn_7, ui->btn_8, ui->btn_9,
//            ui->btn_dot, ui->btn_space
//            // 假设你做了一个空格按钮
//        };


//    for (QPushButton* btn: charButtons) {
//        if(btn) {
//            connect(btn, &QPushButton::clicked, this, &keypadDialog::onCharacterButtonClicked);
//        }
//    }




//}

//keypadDialog::~keypadDialog()
//{
//    delete ui;
//}


//QString keypadDialog::getEnteredText() const
//{
//    return ui->lineEdit_display->text();
//}

//void keypadDialog::setInitialText(const QString &text)
//{
//    ui->lineEdit_display->setText(text);
//}


//void keypadDialog::onCharacterButtonClicked()
//{
//    QPushButton *clickedButton = qobject_cast<QPushButton *>(sender());
//    if (clickedButton) {

//    }
//}





