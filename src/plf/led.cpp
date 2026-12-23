/**
 * @file led.cpp
 * @brief COLOR_MAP contents and Led implementation.
 */
#include "led.h"

namespace plf {

/** @brief Build the table behind COLOR_MAP. */
std::map<Color, Rgb> createColorMap() {
    std::map<Color, Rgb> colors;

    colors.insert(std::make_pair(Color::Red,    Rgb(255, 0, 0)));
    colors.insert(std::make_pair(Color::Blue,   Rgb(0, 0, 255)));
    colors.insert(std::make_pair(Color::Orange, Rgb(255, 165, 0)));
    colors.insert(std::make_pair(Color::Green,  Rgb(0, 128, 0)));
    colors.insert(std::make_pair(Color::Yellow, Rgb(255, 255, 0)));
    colors.insert(std::make_pair(Color::Purple, Rgb(128, 0, 128)));
    colors.insert(std::make_pair(Color::White,  Rgb(255, 255, 255)));
    colors.insert(std::make_pair(Color::Off,   Rgb(0, 0, 0)));

    return colors;
}

const std::map<Color, Rgb> Led::ColorMap = createColorMap();

Led::Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin)
    : Led(redPin, greenPin, bluePin, Rgb(0, 0, 0))
{}

Led::Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin, Rgb rgb)
    : redPin(redPin), greenPin(greenPin), bluePin(bluePin),
      red(rgb.Red), green(rgb.Green), blue(rgb.Blue)
{}

Led::Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin, Color color)
    : Led(redPin, greenPin, bluePin, ColorMap.find(color)->second)
{}

void Led::setColor(Rgb rgb)
{
    this->red = rgb.Red;
    this->green = rgb.Green;
    this->blue = rgb.Blue;
}

void Led::setColor(Color color)
{
    setColor(ColorMap.find(color)->second);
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
