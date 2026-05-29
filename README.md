# 串口调试助手

基于 Qt 的串口调试工具，支持实时数据可视化图表。

## 功能特性

- 串口自动发现与枚举
- 可配置波特率、数据位、停止位、校验位
- 实时接收数据并显示
- 十六进制数据发送
- 接收数据自动存入本地 SQLite 数据库
- 基于 Qt Charts 的实时数据折线图

## 环境要求

- Qt 5.12+ (Core, Gui, SerialPort, Sql, Charts, Widgets 模块)
- C++11 或更高版本

## 构建

```bash
qmake SComAssistant/SComAssistant.pro
make
```

## 使用说明

1. 点击"检测串口"扫描可用串口
2. 配置波特率、数据位、停止位、校验位
3. 点击"打开串口"建立连接
4. 在输入框中输入十六进制数据，点击"发送"
5. 切换到"数据"标签页查看接收数据统计图表

## 项目结构

```
serial-debug/
├── README.md
├── LICENSE
├── .gitignore
└── SComAssistant/
    ├── SComAssistant.pro  # Qt 项目文件
    ├── main.cpp           # 程序入口
    ├── widget.h/cpp       # 主界面（串口逻辑 + 图表）
    └── widget.ui          # UI 布局文件
```

## 开源协议

MIT
