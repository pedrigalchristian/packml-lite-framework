# C++ and design FAQ

Questions that came up while writing the `Led`, `HardwareComponent`, `Subsystem` and
`Microcontroller` classes in `lib/`. Some examples are simplified, or show a mistake
on purpose.

See also: [Where C++ variables get their values](cpp-variable-initialization.md).

The examples leave out the `plf::` namespace and use the old include names, such as
`"led.h"`. In a project, write `#include <plf/led.h>` and `plf::Led`, or add
`using namespace plf;` after the includes. `AudioTimeCapsule` is an example class from the
time-capsule project.

**Contents**

1. [Headers, `.cpp` files and `static`](#1-headers-cpp-files-and-static)
2. [Constructors and initializer lists](#2-constructors-and-initializer-lists)
3. [Inheritance and access](#3-inheritance-and-access)
4. [References and pointers](#4-references-and-pointers)
5. [Design patterns](#5-design-patterns)
6. [Hardware](#6-hardware)
7. [Error message lookup](#7-error-message-lookup)
8. [Putting it together](#8-putting-it-together)
9. [Where to look things up](#9-where-to-look-things-up)

---

## 1. Headers, `.cpp` files and `static`

Some examples in this section use the old `ColorMap`, which the library has since
replaced with a `switch` (see *Why doesn't the library use `std::string` or `std::map`?*).
The rules they show still apply.

### How is a class split between the `.h` and `.cpp` files?

The header says what exists (**declaration**). The `.cpp` creates the things that
exist exactly once (**definition**). Ask: how many of these are there?

| Member | How many? | In `led.h` | In `led.cpp` |
|---|---|---|---|
| Member function | One | `void setColor(Rgb rgb);` | `void Led::setColor(Rgb rgb) { ... }` |
| Static data | One | `static const std::map<Color, Rgb> ColorMap;` | `const std::map<Color, Rgb> Led::ColorMap = createColorMap();` |
| Non-static data | One per object | `uint8_t red;` | No line of its own; set in constructors |

### Are maps treated differently from other variables?

No. The rules depend on where a variable lives, not on its type. A `static uint8_t`
is split exactly like a static map, and a non-static map stays in the header just
like `red`.

One real difference: an uninitialized `uint8_t` member typically holds garbage,
while an uninitialized `std::map` is a valid, empty map.

### Why was there an error on `static std::map<Color, Rgb> Led::ColorMap = ...`?

`static` was in the wrong file. It belongs on the declaration in the header:

```cpp
// led.h
static const std::map<Color, Rgb> ColorMap;

// led.cpp
const std::map<Color, Rgb> Led::ColorMap = createColorMap();
```

### Why does `static` go only in the header?

It means two different things:

- **Inside a class:** one copy shared by all objects.
- **At file scope in a `.cpp`:** visible only inside this file.

On a member definition in the `.cpp`, it would take the second meaning, so the
compiler rejects it. `explicit`, `virtual` and `override` are also header-only.

`const` is different. It is part of the type, so it appears in both places.

### Why do I need `Led::` in the `.cpp`?

In the `.cpp` you are outside the class, so each member needs `Led::` to say where
it belongs. Without it, you define an unrelated standalone function that can't see
`ColorMap`:

```cpp
void setColor(Color color) { ... }        // wrong: a new standalone function
void Led::setColor(Color color) { ... }   // right: the member of Led
```

### Can I define the map without `static`?

| Option | Notes |
|---|---|
| `const` global in `led.cpp` | One copy, hidden from other files. |
| Non-static member | Works, but every `Led` stores its own copy. |
| `inline` variable in the header | Needs C++17. |
| `switch` in `setColor(Color)` | No map at all. Best for limited RAM. |

### How does the non-static version work?

Each object has its own map, filled in by every constructor:

```cpp
Led::Led(/* pins */) : red(0), green(0), blue(0), ColorMap(createColorMap()) {}
```

Use this only when the data can differ between objects. The color table is the
same for every LED, so `static` fits better.

---

## 2. Constructors and initializer lists

### What is an initializer list?

The part after the `:`. It sets members before the constructor body runs:

```cpp
Rgb(uint8_t red, uint8_t green, uint8_t blue)
    : Red(red), Green(green), Blue(blue) {}
```

The member is **outside** the parentheses, and its value is **inside**: `member(value)`.
In `redPin(redPin)`, the outside is the member and the inside is the parameter.

It is required for references, `const` members, and parent classes without a
default constructor. Members are initialized in the order the class declares them,
whatever order the list uses.

### How should I format an initializer list?

The compiler ignores whitespace, so this is about readability. This project uses:

- 4 spaces per level, with no tabs
- The `:` on its own line, indented 4 spaces
- A short list on one line
- A long list split by group, with the names lined up after the `: ` (6 spaces)
- `{}` at the left margin when the body is empty

```cpp
Led::Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin, Rgb rgb)
    : redPin(redPin), greenPin(greenPin), bluePin(bluePin),
      red(rgb.Red), green(rgb.Green), blue(rgb.Blue)
{}
```

If the list calls a parent's constructor, put that first, then the members in the order the class declares them. That is
the order they are initialized in, and a different order can trigger a `-Wreorder`
warning.

### What can go in an initializer list?

1. The parent class
2. The class's own non-static members
3. Another constructor of the same class, on its own (a *delegating constructor*)

Static members can't, because they already exist before any object is created.

### Why `HardwareStateMachine(board)` and not `Microcontroller&(board)`?

The list names the *part of the object* being initialized. `HardwareStateMachine` is
`Subsystem`'s parent. `Microcontroller&` is only the type of the parameter.

`board(&board)` doesn't work in `Subsystem` either, because `board` is a member of
`HardwareStateMachine`, and each class initializes only its own members:

```cpp
Subsystem::Subsystem(Microcontroller& board)
    : HardwareStateMachine(board)    // run the parent's constructor
{}

HardwareStateMachine::HardwareStateMachine(Microcontroller& board)
    : board(&board)                  // member(address of the parameter)
{}
```

### Why doesn't `Led` call its parent's constructor?

It does, automatically. `HardwareComponent` has a default constructor (one with no
arguments), so C++ calls it for you. You only have to write the call when the parent's
constructor needs arguments, or to choose one that takes them, as `Subsystem` does with
`HardwareStateMachine(board)`.

### How does a child class build its parent?

Every child object has a complete parent part inside it, which is built first. Naming
the parent in the initializer list chooses **which** of its constructors to use:

```cpp
AudioTimeCapsule::AudioTimeCapsule(Microcontroller& board, uint8_t redPin, uint8_t greenPin, uint8_t bluePin)
    : Subsystem(board),                 // builds the parent part
      led(redPin, greenPin, bluePin)    // then this class's own member
{}
```

`Subsystem(board)` doesn't create a separate object. Each class passes the board up until
it reaches the one that stores it:

```
AudioTimeCapsule(board, pins)
└── Subsystem(board)
    └── HardwareStateMachine(board)
        └── board(&board)              <- stored here
```

The parts are finished from the top of the family down: `HardwareStateMachine`,
`Subsystem`, `led`, then `AudioTimeCapsule`'s own `{}` body.

**Forgetting it can fail silently.** `Subsystem` also has a constructor with no
arguments, so without `Subsystem(board)` the code still compiles. C++ calls
`Subsystem()` instead, the board is ignored, and the subsystem stays on the `NullBoard`
until something assigns a real one.

### Can one constructor call another?

Yes, but the other constructor must exist and be declared:

```cpp
Led::Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin, Color color)
    : Led(redPin, greenPin, bluePin, ColorMap.find(color)->second)
{}
```

This needs an `Led(pins, Rgb)` constructor, because `->second` is an `Rgb`. It also
assumes the color is in the map: if `find()` returns `end()`, reading `->second` is
undefined behavior.

### What does `explicit` do?

It stops a constructor from being used for automatic conversions:

```cpp
void run(const Subsystem& subsystem);

run(nano);              // without explicit: silently builds a Subsystem from the board
run(Subsystem(nano));   // with explicit: you must write this
```

Use it on single-argument constructors unless you want the conversion.

### Isn't `Initialize()` pointless if the constructor can do the work?

No. Constructors of global objects run too early to touch hardware:

```
1. Global constructors run
2. Arduino's init() sets up timers, PWM and ADC
3. setup() runs           <- call Initialize() here
4. loop() runs repeatedly <- call CyclicLogic() here
```

| | Constructor | `Initialize()` |
|---|---|---|
| Job | Make the object valid in memory | Prepare the hardware |
| Touches hardware? | No | Yes |
| Can run again? | No | Yes, for example after a fault |

### Why can globals in different `.cpp` files be a problem?

C++ doesn't guarantee which file's globals are initialized first. A global LED that
looks up `ColorMap` in its constructor might run before the map is filled. Store
values in constructors, and do the lookups in `setup()`.

---

## 3. Inheritance and access

### What can a child class see?

`public` and `protected` members, but never `private` ones.

| Member is | Same class | Child class | Outside code |
|---|---|---|---|
| `public` | Yes | Yes | Yes |
| `protected` | Yes | Yes | No |
| `private` | Yes | **No** | No |

A private member is still stored inside the child object. The child just can't
access it directly.

### Why aren't constructors inherited?

A child inherits what its parent **has and can do**: its data and functions. A
constructor is different, because it describes how to build one specific class.
`Subsystem(board)` can't know about the `led` that `AudioTimeCapsule` adds:

```
AudioTimeCapsule
├── Subsystem part   <- Subsystem's constructor builds this
└── led              <- only AudioTimeCapsule knows this exists
```

So the child declares its own constructor, and reuses the parent's by calling it:

```cpp
AudioTimeCapsule::AudioTimeCapsule(Microcontroller& board, uint8_t redPin, uint8_t greenPin, uint8_t bluePin)
    : Subsystem(board),                 // builds the Subsystem part
      led(redPin, greenPin, bluePin)    // builds the part this class adds
{}
```

If the child adds nothing that needs arguments, you can ask for the parent's
constructors instead (C++11):

```cpp
class Lights : public Subsystem {
public:
    using Subsystem::Subsystem;   // allows Lights lights(nano);
};
```

### Why `class Led : public HardwareComponent` and not `: protected`?

The word is used in two places, and they answer different questions:

- **On a member** (`protected:`): who can access this member?
- **On the parent** (`: public Parent`): how visible are the inherited members to
  code using the *child*?

The child can use its parent's `protected` members with any kind of inheritance. The
second keyword only changes what everyone else sees:

| In the parent | `: public` | `: protected` | `: private` |
|---|---|---|---|
| `public` becomes | `public` | `protected` | `private` |
| `protected` becomes | `protected` | `protected` | `private` |
| `private` | not accessible | not accessible | not accessible |

With `protected` inheritance, outside code couldn't treat an `Led` as a component:

```cpp
statusLed.registerParent(&machine);   // error: now protected
Component* c = &statusLed;            // error: the relationship is hidden
```

Use `public` inheritance for "is a" relationships, which is nearly always. Always
write it out, because `class Led : HardwareComponent` means `private`.

### Why is `HardwareComponent`'s constructor `protected`?

It is only useful as a base class, and this stops anyone from creating a bare one:

```cpp
HardwareComponent thing;     // error
Led statusLed(9, 10, 11);    // OK
```

### How can client code create an `Led` if that constructor is `protected`?

Client code calls `Led`'s public constructor, and `Led` calls its parent's. Access is
checked where each call is written:

```
main file               Led (public)        HardwareComponent (protected)
Led led(9, 10, 11)  ->  Led(9, 10, 11)  ->  HardwareComponent()
```

### What does `= 0` mean on a virtual function?

It makes the function **pure virtual**: the base class promises it exists, and each
child must implement it. Nothing is being set to zero.

```cpp
virtual void writePwm(uint8_t pin, uint8_t duty) = 0;
```

You can't create an object of a class that still has pure virtual functions, so a
board that forgets `writePwm` is a compile error instead of a silent failure.

Add `override` in the child class so the compiler checks that the signatures match.

### Can a child class add parameters to a virtual function?

Not while overriding it. An override must match the parent's name, parameter types
and `const`. With different parameters, it is a separate function:

```cpp
class Microcontroller {
    virtual bool writeDigital(uint8_t pin) = 0;
};

class ArduinoNano : public Microcontroller {
    bool writeDigital(uint8_t pin, int16_t val);   // a new function, not an override
};
```

The parent's version is still unimplemented, so `ArduinoNano` is abstract and you
can't create one. Code holding a `Microcontroller&`, such as `Led`, can't call the new
version either, because it only sees what `Microcontroller` declares.

If every board needs the parameter, add it to the parent, then match it in each child:

```cpp
virtual void writeDigital(uint8_t pin, bool high) = 0;   // Microcontroller
void writeDigital(uint8_t pin, bool high) override;      // ArduinoNano
```

`override` turns a mismatch into a compile error on that line.

### Why do I get "inherited member is not allowed"?

The `.cpp` defines a function that the class only inherits. For example, `led.cpp`
defines `Led::Initialize()`, but `led.h` doesn't declare it. `Led` inherits
an `Initialize()` from `CyclicFB`, but inheriting a function only lets you *use* the
parent's version. To give `Led` its own version, declare it in `Led` too:

```cpp
// led.h, under public:
void Initialize() override;

// led.cpp
void Led::Initialize() { ... }
```

`override` goes only in the header. The same applies to every inherited function you
replace, such as `CyclicLogic()` or the state hooks:

```cpp
// AudioTimeCapsule.h
void Stopped() override;

// AudioTimeCapsule.cpp
void AudioTimeCapsule::Stopped() { ... }
```

An override **replaces** the parent's version. If you still need what the parent does,
call it yourself:

```cpp
void AudioTimeCapsule::Initialize()
{
    registerComponent(led);
    Subsystem::Initialize();   // still initializes the registered components
}
```

### What does `const` mean after a function's parentheses?

It promises that the function won't change the object it is called on:

```cpp
stateType getCurrentState() const { return currentState; }
```

Changing a member inside it is a compile error. It also lets the function be called on a
`const` object or through a `const` reference:

```cpp
void report(const AudioTimeCapsule& audio)
{
    audio.getCurrentState();               // OK: a const function
    audio.changeState(stateType::STOP);    // error: it might change audio
}
```

`const` applies to different things depending on where it is:

| Code | What can't change |
|---|---|
| `stateType getCurrentState() const` | The object, while this function runs |
| `const std::map<Color, Rgb> ColorMap` | The variable |
| `static const std::map<Color, Rgb> ColorMap` | The variable, and all objects share one copy |
| `const Rgb* color` | The `Rgb`, when reached through this pointer |

`static` and `const` are separate ideas: `static` is about **how many** exist, and `const`
is about **whether it can change**. A `static` member function can't have the trailing
`const`, because it isn't called on an object.

Use it on every function that only reads. Write it in both the `.h` and the `.cpp`.

### Why doesn't `Microcontroller` have a constructor and destructor?

- **Constructor:** it has no data, so the compiler-generated one is enough.
- **Destructor:** a base class needs a `virtual` one if you `delete` objects through
  a base pointer. Boards here live until power-off, so the destructor is `protected`,
  which turns an accidental `delete` into a compile error.

---

## 4. References and pointers

### When do I use each?

| | Reference `&` | Pointer `*` |
|---|---|---|
| Can be empty? | No | Yes, `nullptr` |
| When is it set? | At construction | Any time |
| Can it switch objects? | No | Yes |
| Can be stored in an array? | No | Yes |
| Syntax | `board.writePwm(...)` | `parent->CyclicLogic()` |

Use a reference by default. Use a pointer if the object can be missing, or if it
needs to change later. Pass small values such as `uint8_t`, `Color` and `Rgb` by
value.

With either one, the object must outlive whatever refers to it.

### Why is `board` a pointer and not a reference?

It has to change. `HardwareComponent` and `HardwareStateMachine` start on a `NullBoard`
and are switched to the real board later, and a reference can't be switched.

It is never null: it starts at `&nullBoard`, and the setter only accepts a real object.
That is why `Led` can use `board->` without checking.

`StateMachine* parent = nullptr` is different: a component might never get a parent, so
check it before using it.

### How can a setter take a reference but store a pointer?

Both refer to the same object, and `&` converts from one to the other:

```cpp
Microcontroller* board;                        // member: a pointer

void HardwareComponent::setMicrocontroller(Microcontroller& newBoard)
{
    board = &newBoard;                         // store the address of the object
}
```

`&` means two different things, depending on where it is:

| Where | Example | Meaning |
|---|---|---|
| In a type | `Microcontroller& newBoard` | `newBoard` is a reference |
| In front of a variable | `&newBoard` | The address of `newBoard`, which is a pointer |

A reference is another name for the original object, so `&newBoard` is the address of
the real board, not of a copy.

Each form does a different job. The pointer member can be switched to another board
later. The reference parameter makes the caller supply a real object:

```cpp
led.setMicrocontroller(nano);      // OK
led.setMicrocontroller(nullptr);   // error: not a Microcontroller
```

To go the other way, from a pointer to the object, use `*`: `Microcontroller& b = *board;`.

### Can a class have a pointer to its own type?

Yes. It is the same idea as a linked list node:

```cpp
class Node {
    Node* next = nullptr;             // OK
};

class StateMachine {
    StateMachine* parent = nullptr;   // OK
};
```

A pointer is only an address, so the compiler knows its size (2 bytes on an ATmega328)
even though the class isn't finished yet. A full object inside itself is an error,
because it would contain another one, and so on forever:

```cpp
class StateMachine {
    StateMachine parent;              // error: incomplete type
};
```

A list links each node to the **next** one. Here, each state machine links **up** to its
parent, which makes a tree. The machine at the top has no parent, so its pointer stays
`nullptr`. Check for that before using it.

---

## 5. Design patterns

### How can `Led` work on boards other than Arduino?

Put an abstract interface between them, known as a **hardware abstraction layer**:

```
led.h            -> microcontroller.h               (no Arduino)
arduino_nano.cpp -> arduino_nano.h, Arduino.h
main file        -> led.h, arduino_nano.h
```

`Led` only knows about `Microcontroller`. The Arduino code runs because the virtual
call is resolved while the program runs, not because `Led` depends on it.

This only works if `microcontroller.h` doesn't include `<Arduino.h>`. Keep
`ArduinoNano` in its own files.

### What is dependency injection?

Giving an object what it needs from outside, instead of having it create or find
those things itself:

```cpp
ArduinoNano nano;
Subsystem lights(nano);                // injected through the constructor

Led statusLed(9, 10, 11);
lights.registerComponent(statusLed);   // in setup(): injected through a setter
```

Think of a lamp with a plug instead of one wired into the wall. Constructor injection
is usually preferred, because you can't forget it.

### Why does the subsystem assign the board instead of `Led`'s constructor?

A component already has to be registered, or its `CyclicLogic()` never runs. Assigning
the board in the same step adds nothing extra to forget, and every hardware component
in a subsystem is sure to use the same board.

### How can I register top-down or bottom-up in any order?

Make each parent pass its board on at **two** moments:

1. **When a child is registered:** give it the parent's current board (top-down).
2. **When the parent's own board changes:** give the new board to every child it already
   has (bottom-up).

```cpp
// Moment 1
bool Subsystem::registerComponent(Component& component)
{
    // ... check capacity, add to the list, register the parent
    component.setMicrocontroller(*board);
    return true;
}

// Moment 2
void Subsystem::setMicrocontroller(Microcontroller& newBoard)
{
    HardwareStateMachine::setMicrocontroller(newBoard);   // store it here

    for (int i = 0; i < numberOfComponents; i++)
        components[i]->setMicrocontroller(newBoard);      // pass it down
}
```

Both orders then give the same result (`Machine` is the planned top level):

```
Top-down                               Bottom-up
1. machine has the real board          1. lights registers led  -> led: NullBoard
2. machine registers lights -> real    2. machine registers lights -> lights: real
3. lights registers led     -> real       lights passes it on      -> led: real
```

With only moment 1, bottom-up fails silently: the LED stays on the `NullBoard`.

`setMicrocontroller()` is `virtual`, so each class responds in its own way:

| Class | What it does with the board |
|---|---|
| `Component` | Ignores it (logical components have no pins) |
| `HardwareComponent` | Stores it |
| `Subsystem` | Stores it and passes it to its components |

Each level only talks to its direct children, so this works for any number of levels.
Treating single items and groups the same way is called the **composite pattern**.

**One rule remains:** register everything before calling `Initialize()`. A board assigned
later never had its pins configured.

### Why isn't the microcontroller a `Component`?

A component is a device owned by a subsystem. The microcontroller is a service that
devices use. If it handled reads and writes for every component, it would need to
know about all of them. Instead, each component calls the board for its own pins.

### Why not have `CyclicLogic()` return the pin values?

Every block shares `void CyclicLogic()`, and different components would need
different return types. Something else would also have to route each value to the
right pin.

### Should the machine be the microcontroller?

No. The machine is *what you're building*, and the microcontroller is *what it runs
on*. The machine has a reference to one:

```
main file
├── ArduinoNano nano
└── Machine(nano)
    ├── Subsystem
    │   ├── Led
    │   └── Button
    └── Component
```

Pass the reference down as the abstract `Microcontroller&`, and store it only in
classes that use it.

### Do I need both `HardwareComponent` and `LogicalComponent`?

Only `HardwareComponent`, which holds the board pointer. Logical components can
inherit from `Component` directly.

### Why named pins instead of a list?

`redPin` is clearer and safer than `pins[0]`, and it avoids `std::vector`, which
uses heap memory.

### What if a component has no board?

It uses a board that does nothing, known as the **null object pattern**:

```cpp
class NullBoard : public Microcontroller {
public:
    void configurePin(uint8_t, PinDirection) override {}
    bool readDigital(uint8_t) override { return false; }
    void writeDigital(uint8_t, bool) override {}
    uint16_t readAnalog(uint8_t) override { return 0; }
    void writePwm(uint8_t, uint8_t) override {}
};
```

Every `HardwareComponent` starts on a shared `NullBoard`. Using `nullptr` instead would
need a null check before every hardware call, and missing one would be undefined
behavior.

The downside is that a component you forget to register does nothing, without an error.
If an LED stays dark, check that it was registered before `Initialize()`.

### What is a PLC-style I/O image, and should I use one?

Each cycle: copy all inputs to memory, run all the logic, then write all outputs.

- **Benefits:** every component sees the same inputs, and each output is written
  once per cycle.
- **Costs:** extra RAM, and short input changes between reads can be missed. Keep
  the rotary encoder on interrupts.

It isn't needed yet. It can be added inside the board class later without changing
`Led`.

---

## 6. Hardware

### What should I call the pin count parameters?

Use full names such as `digitalInputCount` instead of `numDi`. Better still, leave
them out of the base class.

### What if my own board has a different number of pins?

The pin count is a fixed fact about each board, so it belongs in that board's class:

```cpp
class MyBoard : public Microcontroller {
    static constexpr uint8_t PIN_COUNT = 32;
    // ...
};
```

Separate input and output counts don't work well, because most pins can do several
jobs. Keep each board's pin assignments together in one place, and pass them to the
components from the main file.

### Can an ATmega328 do analog output?

Not true analog, because it has no DAC. `analogWrite()` produces **PWM**: the pin
switches on and off quickly, and the on-time sets the average voltage. That works
well for dimming LEDs.

On an Uno or Nano, only pins 3, 5, 6, 9, 10 and 11 support it. An RGB LED uses three
of them. This is why the interface function is called `writePwm`.

### Why doesn't the library use `std::string` or `std::map`?

They were removed in version 0.1.0, for four reasons:

1. **They tie the library to an old AVR add-on.** On AVR boards, they only exist through
   the `StandardCplusplus` library, which is no longer maintained. Every project would
   have to depend on it, and a compiler update could break it.
2. **They cost RAM.** On a Nano, an empty `std::string` is 7 bytes. Every component and
   state machine had an unused `std::string name`, which was 7 of the 10 bytes in each
   `CyclicFB`. The color map stored each of its 8 entries as a separate heap block.
3. **Heap memory is risky on 2 KB.** Strings and maps request memory while the program
   runs. It can run out or fragment, which shows up as a crash or strange behavior
   instead of an error. Fixed-size data appears in the build output's RAM total.
4. **The color map could be read before it was filled,** when a global `Led` was created
   with a `Color` (see *Why can globals in different `.cpp` files be a problem?*).

| Before | Now | Why |
|---|---|---|
| `std::map<Color, Rgb> ColorMap` | `Rgb toRgb(Color)`, a `switch` | No heap, kept in flash, no ordering problem |
| `std::string name` | `const char* name = nullptr` | 2 bytes instead of 7, and optional |
| `std::string` in `State` and `Mode` | `const char*` | Same |

A `const char*` points to text written in the code, such as `led.name = "Status LED";`,
without copying it. To build text while the program runs, use a fixed-size `char` array.

The trade-off is convenience: `std::string` can grow and be combined. Nothing in the
framework needs that, and on an 8-bit board it isn't worth the cost. Boards with more
memory, such as the ESP32, can still use them in project code.

### How does `stateName()` work, and what is `F()`?

It turns a state into text, because `Serial.print()` can't print an `enum class`:

```cpp
const __FlashStringHelper* stateName(stateType state)
{
    switch (state) {
        case stateType::STOP: return F("STOP");
        // ... one line per state
    }
    return F("UNKNOWN");
}
```

- **`switch` with `return`:** picks the line that matches. `return` leaves the function, so
  no `break` is needed. `UNKNOWN` is a fallback that should never be reached.
- **`F("STOP")`:** keeps the text in flash (30 KB) instead of copying it to RAM (2 KB).
- **`const __FlashStringHelper*`:** what `F()` returns: a pointer to read-only text in flash.
  The special type tells `Serial.print()` to read from flash, which needs different
  instructions from RAM.

`F()` and `__FlashStringHelper` come from Arduino, so this function belongs in the sketch
and not in `state_machine.h`.

---

## 7. Error message lookup

| Error | Likely cause | Fix |
|---|---|---|
| Error on `static ... Led::ColorMap` | `static` repeated in the `.cpp` | Keep it only in the header |
| Error on `explicit` in a `.cpp` | `explicit` repeated in the `.cpp` | Keep it only in the header |
| `no matching function for call to 'Led::Led(const Rgb&)'` | No constructor takes an `Rgb` | Declare and define one that does |
| `no default constructor exists for class "..."` | The parent's constructor needs arguments, and the child doesn't pass them | Call it in the initializer list, such as `: HardwareStateMachine(board)` |
| `ColorMap` not found inside a function | Missing `Led::` before the function name | Write `void Led::setColor(...)` |
| `inherited member is not allowed` | The `.cpp` defines an inherited function that the child class doesn't declare | Declare it in the child's header with `override` |
| `no instance of constructor ... matches the argument list` | The class has no constructor with those parameters. A parent's constructors aren't inherited. | Declare one in the child that calls the parent's |
| `cannot declare variable ... to be of abstract type` | A pure virtual function isn't implemented, or its parameters don't match | Match the parent's signature and add `override` |
| `'stateMachine' does not name a type` | Misspelled type name, or a missing `#include`. C++ is case-sensitive. | Match the class name exactly: `StateMachine` |
| `undefined reference to Led::...` | Declared in the header but never defined | Add the definition in the `.cpp` |
| `undefined reference to vtable` | A virtual function has no body and no `= 0` | Add `= 0` or a body |
| `ArduinoNano` redefined, or Arduino functions missing | A file named `arduino.h` is picked up instead of `<Arduino.h>` | Use a different name, such as `arduino_nano.h` |

---

## 8. Putting it together

```cpp
// microcontroller.h: no Arduino code
enum class PinDirection { Input, Output };

class Microcontroller {
public:
    virtual void configurePin(uint8_t pin, PinDirection direction) = 0;
    virtual bool readDigital(uint8_t pin) = 0;
    virtual void writeDigital(uint8_t pin, bool high) = 0;
    virtual uint16_t readAnalog(uint8_t pin) = 0;
    virtual void writePwm(uint8_t pin, uint8_t duty) = 0;
protected:
    virtual ~Microcontroller() = default;
};

// component.h
class Component : public CyclicFB {
public:
    void registerParent(StateMachine* parent);
    virtual void setMicrocontroller(Microcontroller&) {}   // ignored by default
    // ...
};

class HardwareComponent : public Component {
protected:
    Microcontroller* board;   // never null
    HardwareComponent();
public:
    void setMicrocontroller(Microcontroller& newBoard) override;
};

// component.cpp
static NullBoard nullBoard;

HardwareComponent::HardwareComponent() : board(&nullBoard) {}

void HardwareComponent::setMicrocontroller(Microcontroller& newBoard)
{
    board = &newBoard;
}

// subsystem.cpp
bool Subsystem::registerComponent(Component& component)
{
    if (numberOfComponents >= MAX_NUMBER_OF_COMPONENTS)
        return false;

    components[numberOfComponents] = &component;
    component.registerParent(this);
    component.setMicrocontroller(*board);
    numberOfComponents++;
    return true;
}

void Subsystem::setMicrocontroller(Microcontroller& newBoard)
{
    HardwareStateMachine::setMicrocontroller(newBoard);

    for (int i = 0; i < numberOfComponents; i++)
        components[i]->setMicrocontroller(newBoard);
}

// led.cpp
Led::Led(uint8_t redPin, uint8_t greenPin, uint8_t bluePin, Rgb rgb)
    : redPin(redPin), greenPin(greenPin), bluePin(bluePin),
      red(rgb.Red), green(rgb.Green), blue(rgb.Blue)
{}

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

// main file
#include <Arduino.h>
#include "arduino_nano.h"
#include "subsystem.h"
#include "led.h"

ArduinoNano nano;
Subsystem lights(nano);
Led statusLed(9, 10, 11);

void setup()
{
    lights.registerComponent(statusLed);   // assigns the board
    lights.Initialize();                   // must come after registering
    statusLed.setColor(Color::Red);
}

void loop()
{
    lights.CyclicLogic();
}
```

---

## 9. Where to look things up

### Where is something like `F()` or `millis()` defined?

In VS Code, hold **Cmd** and click the name, or press **F12**, to jump to its definition.
The Arduino source code is already on your computer:

```
~/.platformio/packages/framework-arduino-avr/cores/arduino/
├── WString.h   F() and __FlashStringHelper
├── Print.h     the print() functions
└── wiring.c    millis() and delay()
```

### Which documentation should I use?

| Question | Where |
|---|---|
| How do I use an Arduino function? | [Arduino language reference](https://docs.arduino.cc/language-reference/) |
| How does it work inside? | [ArduinoCore-avr source code](https://github.com/arduino/ArduinoCore-avr) |
| How do flash, RAM and interrupts work on AVR? | [avr-libc manual](https://avrdudes.github.io/avr-libc/avr-libc-user-manual/) |
| What can the chip do (timers, PWM, pins)? | The ATmega328P datasheet from Microchip |
| Is it standard C++? | [cppreference.com](https://en.cppreference.com) |

### How do I tell whether something is C++ or Arduino?

- **Search for it on cppreference.** `const`, `switch` and `std::map` are there. `F()`,
  `millis()` and `Serial` aren't, so they come from Arduino.
- **Check whether it needs `<Arduino.h>`.** If it does, it belongs in `ArduinoNano` or the
  sketch, not in classes such as `Led` or `StateMachine`.
- **Names that start with two underscores,** such as `__FlashStringHelper`, are reserved for
  compilers and libraries. Don't create your own.
