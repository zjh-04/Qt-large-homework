# MyAccount · 桌面记账与收支分析

C++17 / Qt Widgets / Qt Charts / Qt SQL · 团队课程项目

从录入一笔收支开始，在分析视图查看账目，并设置财务目标。仓库中保留了两个开发阶段，**最终版请打开 [Qt_large_homework_finished/MyAccount](Qt_large_homework_finished/MyAccount)**。

## 运行最终版

1. 在 Qt Creator 中打开 [MyAccount.pro](Qt_large_homework_finished/MyAccount/MyAccount.pro)，选择已安装 Widgets、Charts 和 SQL 模块的 Qt 构建套件。
2. 运行 qmake 并构建。在 Qt Creator 的运行设置中确认工作目录。
3. 将仓库根目录的三个示例 TXT 文件复制到工作目录。默认配置下可先检查可执行文件所在目录。
4. 启动程序，用课程演示数据体验记账、分析和目标设定。演示账户说明见[原始课程说明](https://github.com/zjh-04/Qt-large-homework/blob/7dbfbc0f74d0078cb1a5e44bf38b53c745300b84/README.md)。

## 源码导航

| 从哪里开始 | 对应功能 |
| --- | --- |
| [main.cpp](Qt_large_homework_finished/MyAccount/main.cpp) · [menu.cpp](Qt_large_homework_finished/MyAccount/menu.cpp) | 应用启动与页面入口 |
| [recordsInput.cpp](Qt_large_homework_finished/MyAccount/recordsInput.cpp) | 收支记录录入 |
| [analyze.cpp](Qt_large_homework_finished/MyAccount/analyze.cpp) | 账目分析与图表 |
| [goalsetting.cpp](Qt_large_homework_finished/MyAccount/goalsetting.cpp) | 目标设置 |

[课程实验报告](实验报告.pdf) · [早期版本](MyAccount)
