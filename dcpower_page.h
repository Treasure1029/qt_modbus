#ifndef DCPOWER_PAGE_H
#define DCPOWER_PAGE_H

#include <QWidget>

namespace Ui {
class dcPower_page;
}

class dcPower_page : public QWidget
{
    Q_OBJECT

public:
    explicit dcPower_page(QWidget *parent = nullptr);
    ~dcPower_page();

signals:
    void backToMain();

public slots:
    void on_pushButton_backMain_clicked();        // 返回主界面

private:
    Ui::dcPower_page *ui;
};

#endif // DCPOWER_PAGE_H
