#pragma once

// Host-side stand-ins for the small part of Arduino and Servo used here.
// This directory is never included by the Arduino IDE.
#include <array>
#include <string>
#include <vector>

constexpr int A0 = 14, A1 = 15, A2 = 16, A3 = 17;
constexpr int LOW = 0, HIGH = 1, INPUT_PULLUP = 2;

static std::array<int, 20> inputs{}, modes{};
static unsigned long waitMs = 0;

inline void pinMode(int pin, int mode) { modes.at(pin) = mode; }
inline int digitalRead(int pin) { return inputs.at(pin); }
inline int analogRead(int pin) { return inputs.at(pin); }
inline void delay(unsigned long ms) { waitMs += ms; }

inline long map(long x, long inMin, long inMax, long outMin, long outMax) {
    return (x - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}

struct Servo {
    int pin = -1;
    int angle = -1;
    void attach(int p) { pin = p; }
    void write(int a) { angle = a; }
};

struct SerialPort {
    unsigned long baud = 0;
    std::vector<std::string> lines;
    void begin(unsigned long rate) { baud = rate; }
    void println(const char* line) { lines.emplace_back(line); }
};

static SerialPort Serial;
