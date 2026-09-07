#include "recordsInput.h"
#include "ui_recordsInput.h"
#include "menu.h"
#include <QComboBox>
#include <QCloseEvent>
#include <QRadioButton>
#include <QMessageBox>
#include <QCoreApplication>
#include <QPropertyAnimation>
#include <QGraphicsDropShadowEffect>

// 与分析模块的分类数组保持同一顺序：餐饮/娱乐/通勤/日用/医疗/书籍/礼品/旅行/服化/电子/订阅
static const QStringList kExpenseTypeNames = {
    "FoodCosts", "EntertainCosts", "TransportCosts", "NecessityCosts", "MedicalCosts",
    "BookCosts", "GiftCosts", "TravelCosts", "DressCosts", "DigitalCosts", "SubscribeCosts"
};

// 收入分类：与 in_kind_t 枚举对齐（1~5）
static const QStringList kIncomeTypeNames = {
    "Salary", "Tutor", "Management", "Part_time", "Parent"
};

Record::Record(QWidget *parent, Menu *menu, QString username)
    : QMainWindow(parent), recordsInputUi(new Ui::recordsInput), menuWindow(menu)
{
    this->username = username;
    recordsInputUi->setupUi(this);
    setWindowTitle("收支记录");

    // 默认选择“支出”，并让下拉框与单选状态联动
    connect(recordsInputUi->income, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked) {
            recordsInputUi->recordType->clear();
            recordsInputUi->recordType->addItems(kIncomeTypeNames);
        }
    });
    connect(recordsInputUi->cost, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked) {
            recordsInputUi->recordType->clear();
            recordsInputUi->recordType->addItems(kExpenseTypeNames);
        }
    });
    recordsInputUi->cost->setChecked(true);   // 触发 toggled -> 填充支出类型

    recordsInputUi->dateEdit->setDate(QDate::currentDate());
    connect(recordsInputUi->recordBack, &QPushButton::clicked, this, &Record::onBackButtonClicked);
    connect(recordsInputUi->recordConfirm, &QPushButton::clicked, this, &Record::onConfirmPressed);
    setupButtonAnimations();
}

void Record::setupButtonAnimations()
{
    // 为按钮添加悬停动画效果
    QList<QPushButton*> allButtons = findChildren<QPushButton*>();
    foreach (QPushButton* button, allButtons) {
        button->setAttribute(Qt::WA_Hover, true);

        // 创建按钮悬停效果
        QGraphicsDropShadowEffect *effect = new QGraphicsDropShadowEffect(button);
        effect->setBlurRadius(10);
        effect->setColor(QColor(0, 0, 0, 80));
        effect->setOffset(0, 0);
        button->setGraphicsEffect(effect);

        // 存储原始大小
        button->setProperty("originalSize", button->size());
    }
}

void Record::onBackButtonClicked()
{
    if (menuWindow) {
        menuWindow->show(); // 显示 Menu 界面
        this->hide(); // 隐藏 Record 界面
    }
}

void Record::fillDate(){
    date = recordsInputUi->dateEdit->date();
}

void Record::fillCategory(){
    if(recordsInputUi->cost->isChecked()){
        this->category = 2;
    }
    else if(recordsInputUi->income->isChecked()){
        this->category = 1;
    }
}

void Record::fillType(){
    // 下拉索引从 0 开始，存储值从 1 开始，与分析模块的 value3 - 1 索引对齐
    accountType = recordsInputUi->recordType->currentIndex() + 1;
}

void Record::fillAmount(){
    accountAmount = recordsInputUi->recordAmount->value();
}

// 关闭窗口（X/退出）时恢复主菜单显示；窗口仅隐藏，下次点击可复用
void Record::closeEvent(QCloseEvent *event)
{
    if (menuWindow) {
        menuWindow->show();
    }
    event->accept();
}

void Record::onConfirmPressed(){
    fillDate();
    fillCategory();
    fillType();
    fillAmount();

    if (accountAmount <= 0.0) {
        QMessageBox::warning(this, "保存失败", "金额必须大于 0");
        return;
    }

    QString appDir = QCoreApplication::applicationDirPath();
    QString filePath = appDir + "/" + username + "_record.txt";

    QFile file(filePath);
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        qWarning() << "Error when opening the file:" << file.errorString();
        QMessageBox::warning(this, "保存失败", "无法写入记录文件");
        return;
    }

    QTextStream out(&file);
    // 日期补零为 yyyy-MM-dd，保证与 SQLite 字符串比较一致（近30天查询依赖字典序）
    QString dateStr = QString("%1-%2-%3")
                          .arg(date.year())
                          .arg(date.month(), 2, 10, QChar('0'))
                          .arg(date.day(), 2, 10, QChar('0'));
    out << dateStr << "-" << category << "-"
        << QString::number(accountAmount, 'f', 2) << "-" << accountType << "\n";
    file.close();

    if (category == 1) { // 收入
        emit incomeRecorded();
    } else if (category == 2) { // 支出
        emit expenseRecorded();
    }

    // 清空输入字段而非关闭窗口
    recordsInputUi->recordAmount->setValue(0.0);
    recordsInputUi->recordType->setCurrentIndex(0);

    QMessageBox::information(this, "保存成功", "记录已成功保存！");
}
