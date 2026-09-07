#ifndef RECORD_H
#define RECORD_H

#include <QMainWindow>
#include <QWidget>
#include <QDate>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QCloseEvent>

class Menu;

QT_BEGIN_NAMESPACE
namespace Ui {
class recordsInput;
}
QT_END_NAMESPACE

// 支出分类：存储值 1~11，与分析模块的分类索引（value3 - 1）严格对齐
typedef enum {
    FoodCosts = 1,
    EntertainCosts = 2,
    TransportCosts = 3,
    NecessityCosts = 4,
    MedicalCosts = 5,
    BookCosts = 6,
    GiftCosts = 7,
    TravelCosts = 8,
    DressCosts = 9,
    DigitalCosts = 10,
    SubscribeCosts = 11
} out_kind_t;

// 收入分类：存储值 1~5，与分析模块的收入分类索引（value3 - 1）严格对齐
typedef enum {
    Salary = 1,
    Tutor = 2,
    Management = 3,
    Part_time = 4,
    Parent = 5
} in_kind_t;

class Record : public QMainWindow
{
    Q_OBJECT
protected:
    void closeEvent(QCloseEvent *event) override; // 关闭窗口时通知主菜单恢复显示

signals:
    void incomeRecorded();   // 记录一笔收入（成就系统监听）
    void expenseRecorded();  // 记录一笔支出（成就系统监听）

private:
    int category;      // 收入 = 1，支出 = 2
    int accountType;   // 类型编号（与枚举一致，从 1 开始）
    QDate date;
    double accountAmount;
    Menu *menuWindow;
    Ui::recordsInput *recordsInputUi;
    QString username;

public:
    Record(QWidget *parent = nullptr, Menu *menu = nullptr, QString username = "");

public slots:
    void fillDate();
    void fillCategory();
    void fillType();
    void fillAmount();
    void onConfirmPressed();
    void onBackButtonClicked();
    void setupButtonAnimations();
};

#endif // RECORD_H
