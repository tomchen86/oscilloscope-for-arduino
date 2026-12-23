# Oscilloscope for Arduino

A small desktop program that plots the voltage read by an Arduino in real time. It is written in C++
with Qt and reads the values over a serial port. I made it in early 2023.

It is a simple proof of concept: it draws one channel on fixed axes of 20 seconds and 0–5000 mV, with
no trigger, zoom or pause.

## How it works

1. A timer fires about 30 times a second and reads the bytes waiting on the serial port.
2. The program finds a reading in those bytes and stores it in a 600-point ring buffer.
3. `QPainter` redraws the axes and the waveform. Once the plot is full, it scrolls to the left.

| File | Contents |
|---|---|
| `mainwindow.cpp` | Reading the samples, drawing the axes and the waveform |
| `config.cpp` | Plot position, size and scale |
| `Serial.cpp`, `SerialClass.h` | Windows serial port access (third-party, see [Credits](#credits)) |

## Data format

The Arduino sketch is not included. The program expects 9600 baud and
looks for a colon, any two characters, then a four-digit reading from `0000` to `1023`. For example,
`A0:  0512` is drawn at about half of the full scale.

## Building

You need **Windows**, because the serial code uses the Windows API, and CMake with Qt 6
(Widgets and Linguist Tools). It was originally built with Qt 6.4.2 and MinGW 64-bit.

```
cmake -S . -B build -DCMAKE_PREFIX_PATH=<path to Qt>
cmake --build build
```

The port is set to `COM3` in `mainwindow.cpp`. Change it there if your Arduino uses another one.

## Credits

`Serial.cpp` and `SerialClass.h` are based on the example
[Arduino and C++ (for Windows)](https://web.archive.org/web/2018/https://playground.arduino.cc/Interfacing/CPPWindows)
from the Arduino Playground.

The rest of the program is my own work. [Claude](https://claude.com/claude-code) wrote this README and helped
put the repository together.
