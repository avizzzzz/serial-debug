# Serial Port Debug Assistant

A Qt-based serial port debugging tool with real-time data visualization.

## Features

- Serial port discovery and enumeration
- Configurable baud rate, data bits, stop bits, parity
- Real-time data reception and hex display
- Hex data transmission
- Received data stored in local SQLite database
- Real-time data chart visualization (Qt Charts)

## Requirements

- Qt 5.12+ (Core, Gui, SerialPort, Sql, Charts, Widgets modules)
- C++11 or later

## Build

```bash
qmake SComAssistant/SComAssistant.pro
make
```

## Usage

1. Click "搜索串口" to discover available serial ports
2. Configure baud rate, data bits, stop bits, and parity
3. Click "打开串口" to connect
4. Send hex data via the input field and "发送" button
5. Switch to the second tab to view data charts

## Project Structure

```
serial-debug/
├── README.md
├── LICENSE
├── .gitignore
└── SComAssistant/
    ├── SComAssistant.pro  # Qt project file
    ├── main.cpp           # Entry point
    ├── widget.h/cpp       # Main widget (serial logic + charts)
    └── widget.ui          # UI layout file
```

## License

MIT
