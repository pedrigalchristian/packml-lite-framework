#include "plf/encoder.h"
#include "plf/arduino_nano.h"
#include "plf/digital_input.h"


#define ENC_PIN_A 17U
#define ENC_PIN_B 2
#define ENC_BUTTON 3

/// Print a label, a value, and a delimiter on one Serial line.
#define printt(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)
;

plf::ArduinoNano nano;
plf::Encoder encoder = plf::Encoder(ENC_PIN_A, ENC_PIN_B);
plf::DigitalInput button = plf::DigitalInput(ENC_BUTTON);

void setup()
{
    Serial.begin(115200);

    // Encoder setup
    encoder.setMicrocontroller(nano);
    encoder.Initialize();

    // Button setup
    button.setMicrocontroller(nano);
    button.Initialize();

}

void loop()
{
    encoder.CyclicLogic();
    button.CyclicLogic();

    printt("Encoder value: ", encoder.getCount(), "\t");
    printt("Button value: ", button.getValue(), "\n");
}