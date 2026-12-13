//Lib imports
#include <Arduino.h>

//File imports
#include "joystickController.h"

//Definitions
#define JOY_X_PIN 34
#define JOY_Y_PIN 35

//Global file variables
int xJoystickCalibratedValue;
int yJoystickCalibratedValue;

int deadzone = 50;

int rawX;
int rawY;

int mappedX;
int mappedY;

void calibrateJoysticks(){ //Method do calibrate joysticks upon start
    int totalXJoystickValue = 0;
    int totalYJoystickValue = 0;
    int sampleCount = 5;

    for (int i = 0; i < sampleCount; i++){
        totalXJoystickValue += analogRead(JOY_X_PIN);
        totalYJoystickValue += analogRead(JOY_Y_PIN);
        delay(50);
    }

    xJoystickCalibratedValue = totalXJoystickValue / sampleCount;
    yJoystickCalibratedValue = totalYJoystickValue / sampleCount;
}

joystickValues readJoysticks(){ //Method to read joysticks, return transformed (mapped) values
    rawX = analogRead(JOY_X_PIN);
    rawY = analogRead(JOY_Y_PIN);

    return transformJoystickValues(rawX, rawY);
}

joystickValues transformJoystickValues(int rawX, int rawY){ //Method do transform (map) values
    //X Joystick handling
    if (rawX < xJoystickCalibratedValue - deadzone){
        mappedX = map(rawX, 0, xJoystickCalibratedValue - deadzone, -1000, 0);
    } else if (rawX > xJoystickCalibratedValue + deadzone){
        mappedX = map(rawX, xJoystickCalibratedValue + deadzone, 4095, 0, 1000);
    } else{
        mappedX = 0;
    }
    
    //Y Joystick handling
    if (rawY < yJoystickCalibratedValue - deadzone){
       mappedY = map(rawY, 0, yJoystickCalibratedValue - deadzone, -1000, 0);
    } else if (rawY > yJoystickCalibratedValue + deadzone){
        mappedY = map(rawY, yJoystickCalibratedValue + deadzone, 4095, 0, 1000);
    } else{
        mappedY = 0;
    }

    mappedX = constrain(mappedX, -1000, 1000);
    mappedY = constrain(mappedY, -1000, 1000);

    return{mappedX, mappedY};
}