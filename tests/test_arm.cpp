#include <cassert>
#include <iostream>
#include "../RoboticArm/RoboticArm.ino"

#ifdef NDEBUG
#error "Tests require assertions. Remove -DNDEBUG."
#endif

int main() {
    const Servo* motors[] = {&servoBase, &servoShoulder, &servoElbow, &servoGripper};
    const int pins[] = {3, 5, 6, 9};
    const int limits[] = {180, 60, 60, 60};
    inputs[7] = inputs[8] = HIGH;
    setup();
    for (int i = 0; i < 4; ++i) {
        assert(motors[i]->pin == pins[i]);
        assert(motors[i]->angle == limits[i] / 2);
    }
    assert(modes[7] == INPUT_PULLUP && modes[8] == INPUT_PULLUP);
    assert(Serial.baud == 9600);

    // Sweep one axis at a time. Verify the other three stay centered.
    for (int axis = 0; axis < 4; ++axis) {
        for (int adc = 0; adc <= 1023; ++adc) {
            for (int i = 0; i < 4; ++i)
                inputs[A0 + i] = (axis == i) ? adc : 512;
            waitMs = 0;
            loop();
            for (int i = 0; i < 4; ++i) {
                const int expected = (i == axis) ? adc * limits[i] / 1023 : limits[i] / 2;
                assert(motors[i]->angle == expected);
            }
            assert(Serial.lines.empty());
            assert(waitMs == 15);
        }
    }
    for (int mask = 0; mask < 4; ++mask) {
        inputs[7] = (mask & 1) ? LOW : HIGH;
        inputs[8] = (mask & 2) ? LOW : HIGH;
        std::vector<std::string> expected;
        if (mask & 1) expected.emplace_back("Joystick 1 button pressed!");
        if (mask & 2) expected.emplace_back("Joystick 2 button pressed!");
        for (int repeat = 0; repeat < 2; ++repeat) {
            Serial.lines.clear();
            loop();
            assert(Serial.lines == expected);
        }
    }
    std::cout << "PASS: setup, 4096 axis cases, 4 button combinations and held switches.\n";
}
