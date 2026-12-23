# Where C++ variables get their values

Where a variable is initialized depends on **where it lives**, not on its type.
An `int` and a `std::map` follow the same rules.

| Where it lives | Where it gets its value | `int` | `map` |
|---|---|---|---|
| Local or global variable | Where you define it | `int x = 5;` | `std::map<Color, Rgb> m = createColorMap();` |
| Non-static member | Constructor, or a default in the class | `red(0)` or `uint8_t red = 0;` | `ColorMap(createColorMap())` or `ColorMap = createColorMap();` |
| Static member | Once, in the `.cpp` | `int Led::count = 0;` | `std::map<Color, Rgb> Led::ColorMap = createColorMap();` |

The examples use the `Led` class and assume `createColorMap()` returns a filled
`std::map<Color, Rgb>`.

## Local or global variable

The variable is created and given its value on the same line:

```cpp
int x = 5;
std::map<Color, Rgb> m = createColorMap();
```

## Non-static member: one per object

Every `Led` has its own copy, so the value is set each time an object is
constructed. There is no separate `Led::ColorMap = ...` line in the `.cpp`.

```cpp
// led.h
class Led {
    public:
        Led();
    private:
        uint8_t red;
        std::map<Color, Rgb> ColorMap;
};

// led.cpp
Led::Led() : red(0), ColorMap(createColorMap()) {}
```

Every constructor must do this. Alternatively, give the members defaults in the
class, and every constructor will use them unless it overrides them:

```cpp
// led.h
uint8_t red = 0;
std::map<Color, Rgb> ColorMap = createColorMap();
```

For the map default, `createColorMap()` must be declared above the class and
must not be `static` in `led.cpp`.

If a member is left uninitialized, a `uint8_t` typically holds a garbage value,
while a `std::map` is a valid, empty map.

## Static member: one shared by all objects

The header declares it, and the `.cpp` creates it once:

```cpp
// led.h
class Led {
    private:
        static std::map<Color, Rgb> ColorMap;
};

// led.cpp
std::map<Color, Rgb> Led::ColorMap = createColorMap();
```

`static` appears only in the header. At file scope in a `.cpp`, it would instead
mean "visible only in this file", so the compiler rejects it on this line.

## How this splits across `.h` and `.cpp`

Things that exist **once** are declared in the header and defined in the `.cpp`.

| Member | How many exist? | In `led.h` | In `led.cpp` |
|---|---|---|---|
| Member function | One | `void setColor(Rgb rgb);` | `void Led::setColor(Rgb rgb) { ... }` |
| Static data | One | `static std::map<Color, Rgb> ColorMap;` | `std::map<Color, Rgb> Led::ColorMap = createColorMap();` |
| Non-static data | One per object | `uint8_t red;` | No line of its own; set in constructors |

## Which to use for the color table

The colors are the same for every LED, so a non-static map wastes RAM on
duplicate copies. On an ATmega328 (2 KB of RAM), prefer a single shared map or,
better, a `switch` statement with no map at all.
