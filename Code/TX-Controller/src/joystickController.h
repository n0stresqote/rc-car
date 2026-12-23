#pragma once
struct joystickValues {int x; int y;};

void calibrateJoysticks();
joystickValues readJoysticks();
joystickValues transformJoystickValues(int rawX, int rawY);