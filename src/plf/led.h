/**
 * @file led.h
 * @brief RGB color types, a named color table, and an Led value class.
 *
 * @author Christian Pedrigal
 */
#pragma once
#ifndef PLF_LED_H
#define PLF_LED_H
#include <stdint.h>
#ifdef __AVR__
#include <StandardCplusplus.h> // std::string and std::map on AVR
#endif
#include <map>
#ifdef __AVR__
#include <utility.h>
#else
#include <utility>
#endif
#include "component.h"
#include "microcontroller.h"

namespace plf {

// LED Object
/** @brief An 8-bit red, green, blue triple. */
struct Rgb {
    uint8_t Red;
    uint8_t Green;
    uint8_t Blue;

    Rgb(uint8_t red, uint8_t green, uint8_t blue)
        : Red(red), Green(green), Blue(blue) {}
} ;  

/** @brief Named colors available in COLOR_MAP. */
enum class Color
{
    Red,
    Orange,
    Yellow,
    Green,
    Blue,
    Purple,
    White,
    Off
};

/**
 * @brief An RGB LED on three PWM pins.
 *
 * setColor() stores the target color; CyclicLogic() writes it to the pins.
 */
class Led : public HardwareComponent
{
    public:
        /** @brief An LED on the given PWM pins, starting off. */
        explicit Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin);

        /** @brief An LED on the given PWM pins, starting at an RGB value. */
        explicit Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin, Rgb rgb);

        /** @brief An LED on the given PWM pins, starting at a named color. */
        explicit Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin, Color color);

        // Setters
        /** @brief Copy a color into red/green/blue. */
        void setColor(Rgb rgb);

        void setColor(Color color);

        /** @brief Configure the three pins as outputs. */
        void Initialize() override;

        /** @brief Write the current color to the pins. */
        void CyclicLogic() override;

    private:
        // Pin numbers
        uint8_t redPin;
        uint8_t greenPin;
        uint8_t bluePin;

        // PWM values (0-255)
        uint8_t red;
        uint8_t green;
        uint8_t blue;  

        static const std::map<Color, Rgb> ColorMap;
};

} // namespace plf

#endif
