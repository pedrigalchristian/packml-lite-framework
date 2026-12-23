/**
 * @file led.cpp
 * @brief Named color values and the Led implementation.
 */
#include "led.h"

namespace plf {

Rgb toRgb(Color color)
{
    switch (color) {
        case Color::Red:    return Rgb(255, 0, 0);
        case Color::Orange: return Rgb(255, 165, 0);
        case Color::Yellow: return Rgb(255, 255, 0);
        case Color::Green:  return Rgb(0, 128, 0);
        case Color::Blue:   return Rgb(0, 0, 255);
        case Color::Purple: return Rgb(128, 0, 128);
        case Color::White:  return Rgb(255, 255, 255);
        case Color::Off:    return Rgb(0, 0, 0);
    }
    return Rgb(0, 0, 0);
}

Led::Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin)
    : Led(redPin, greenPin, bluePin, Rgb(0, 0, 0))
{}

Led::Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin, Rgb rgb)
    : redPin(redPin), greenPin(greenPin), bluePin(bluePin),
      red(rgb.Red), green(rgb.Green), blue(rgb.Blue)
{}

Led::Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin, Color color)
    : Led(redPin, greenPin, bluePin, toRgb(color))
{}

void Led::setColor(Rgb rgb)
{
    this->red = rgb.Red;
    this->green = rgb.Green;
    this->blue = rgb.Blue;
}

void Led::setColor(Color color)
{
    setColor(toRgb(color));
}

void Led::Initialize()
{
    board->configurePin(redPin, PinDirection::Output);
    board->configurePin(greenPin, PinDirection::Output);
    board->configurePin(bluePin, PinDirection::Output);
}

void Led::CyclicLogic()
{
    board->writePwm(redPin, red);
    board->writePwm(greenPin, green);
    board->writePwm(bluePin, blue);
}

} // namespace plf
