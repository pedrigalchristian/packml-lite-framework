# packml-lite-framework

A lightweight, PackML-style framework for microcontroller projects:

- **Machine** runs **Subsystems**, which run **Components** such as an `Led`.
- Each is a state machine or cyclic block, scanned once per `loop()`, like a PLC.
- Hardware access goes through the `Microcontroller` interface, so the same code can run
  on different boards. `ArduinoNano` and `NullBoard` are included.

Status: early development (`0.x`), so the design may still change.

## Use in a PlatformIO project

```ini
lib_deps =
    https://github.com/pedrigalchristian/packml-lite-framework.git#v0.1.0
```

```cpp
#include <plf/machine.h>
#include <plf/led.h>
```

Everything is in the `plf` namespace:

```cpp
plf::ArduinoNano nano;
plf::Machine machine(nano);
```

See `examples/blink` for a complete sketch, and `docs/` for a C++ and design FAQ.

## Develop

```sh
pio test -e native                                                  # run the tests
pio ci examples/blink/blink.cpp --lib . --board nanoatmega328new    # build the example
```

## License

MIT. See `LICENSE`.
