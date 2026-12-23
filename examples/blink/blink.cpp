/**
 * @file blink.cpp
 * @brief Blink an RGB LED red through a Machine and a Subsystem.
 */
#include <Arduino.h>
#include <plf/arduino_nano.h>
#include <plf/machine.h>
#include <plf/led.h>

#define RED_PIN A1
#define GREEN_PIN A0
#define BLUE_PIN A2

ArduinoNano nano;
Machine machine(nano);
Subsystem lights;
Led led(RED_PIN, GREEN_PIN, BLUE_PIN);

void setup()
{
    lights.registerComponent(led);
    machine.registerSubsystem(lights);
    machine.Initialize();
}

void loop()
{
    led.setColor(Color::Red);
    machine.CyclicLogic();
    delay(1000);

    led.setColor(Color::Off);
    machine.CyclicLogic();
    delay(1000);
}
