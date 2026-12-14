# Qt Chat App: Laptop ↔ Orange Pi 3B over TCP

A Qt desktop client that chats with a C++ TCP server running on an **Orange Pi 3B**. Every message the board receives also blinks an LED, driven through the Linux GPIO character device with `ioctl`.

This is the application part of my **Embedded Linux Diploma** final project (Edges for Training). The custom Yocto image for the board has its own repository and step-by-step guide:
**[Custom Embedded Linux for the Orange Pi 3B (Yocto Project)](https://github.com/Mohamedyasser-07/Orange-Pi-3B-Custom-Embedded-Linux-Yocto-Project-)**

## How it works

```
+---------------------+      TCP, port 8080      +--------------------------+
|  Laptop             | -----------------------> |  Orange Pi 3B            |
|  Qt client (GUI)    | <----------------------- |  C++ server (terminal)   |
+---------------------+                          |    └─ LED blinks 3 times |
                                                 +--------------------------+
```

1. The server on the board listens on port `8080`.
2. The Qt client connects to the board when it starts.
3. You send a message from the GUI; the server prints it and blinks the LED.
4. You type a reply in the board's terminal, and it appears in the GUI.

## Features

- **Qt client:** `QTcpSocket` with signals and slots, connection status label, chat history and message input
- **TCP server:** POSIX sockets (`socket`, `bind`, `listen`, `accept`)
- **GPIO control:** `LedControl` C++ class using RAII; the line is requested in the constructor, then turned off and released in the destructor

## Project structure

```
.
├── CMakeLists.txt         # Qt client build
├── main.cpp
├── widget.cpp / widget.h  # client logic
├── widget.ui              # GUI layout
└── board/                 # runs on the Orange Pi
    ├── server.cpp         # TCP server
    ├── gpio_control.cpp
    └── gpio_control.h
```

## Requirements

| Side | Needs |
|---|---|
| Laptop | Qt 6 (Widgets, Network), CMake 3.16+, a C++17 compiler |
| Board | Orange Pi 3B running Linux, `g++`, an LED with a suitable resistor |

Both devices must be on the same network.

## Getting started

### 1. Run the server on the board

Copy the `board/` folder to the Orange Pi, then:

```bash
cd board
g++ -std=c++17 server.cpp gpio_control.cpp -o server
sudo ./server      # or ./server if you are logged in as root
```

The LED is on `/dev/gpiochip4`, line `12`. To use another pin, change this line in `server.cpp`:

```cpp
LedControl myLed("/dev/gpiochip4", 12);
```

### 2. Set the board's IP address

Find it with `ip a` on the board, then update it in `widget.cpp`:

```cpp
QString ipAddress = "192.168.10.237";
```

### 3. Build and run the client on the laptop

```bash
cmake -S . -B build
cmake --build build
./build/test
```

You can also open `CMakeLists.txt` in Qt Creator and press Run.

Start the server **before** the client, because the client tries to connect only once, at startup.

## Current limitations

- One client at a time; the server exits when the client disconnects.
- The chat is turn-based: the server waits for your reply before it reads the next message.
- The board's IP address is hard-coded in the client.

## Possible improvements

- IP and port fields with a Connect button in the GUI
- A multithreaded or `select()`-based server for full-duplex chat and multiple clients
- Moving from the legacy GPIO ioctl interface to the v2 API or `libgpiod`
- A Yocto recipe that builds the server into the image

## Author

**Mohamed Yasser** · [GitHub](https://github.com/Mohamedyasser-07)
