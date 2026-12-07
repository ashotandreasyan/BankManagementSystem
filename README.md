# Bank Management System

College starter project in C++/Qt with a MySQL database. The GUI currently supports customer creation and listing; account and transaction screens can be added on top of the included schema.

## macOS setup

Install Qt 6, CMake, and MySQL. Run `schema.sql` in MySQL Workbench, TablePlus, or SQLyog on Windows. If your MySQL password is not empty, update the credentials near the bottom of `main.cpp`.

```bash
cmake -S . -B build
cmake --build build
./build/BankManagementSystem
```

Qt's MySQL driver (`QMYSQL`) must be installed/built for the Qt installation. For a college submission, the next recommended features are login, account creation, deposit/withdrawal validation, transfer, and transaction history.
