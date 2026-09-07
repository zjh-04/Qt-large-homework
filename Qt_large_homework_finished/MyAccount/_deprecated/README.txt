此目录存放从构建中移除的旧文件（不参与 MyAccount.pro 编译），
如需恢复，请将其移回 MyAccount 目录并视需要加入 .pro。

- function.cpp / function.h : 未被任何活跃模块继承/引用的空基类
- record.cpp  / record.h    : 旧版收支录入实现（写入公共 rec/records.txt，
                              已被按用户隔离的 recordsInput 取代；且 record.h 与
                              recordsInput.h 头文件保护宏冲突）
- recentRecords.ui          : 未在 FORMS 中注册的残留界面
- img.qrc / rec.qrc         : 空的、未在 RESOURCES 中引用的资源文件
