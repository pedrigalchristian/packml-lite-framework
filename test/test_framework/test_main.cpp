/**
 * @file test_main.cpp
 * @brief Host tests for the framework, using a fake board. Run: pio test -e native
 */
#include <unity.h>
#include <plf/machine.h>
#include <plf/led.h>
#include <plf/timer.h>

using namespace plf;

/** @brief Records what the framework does to the pins. */
class FakeBoard : public Microcontroller
{
public:
    int configured = 0;
    uint8_t duty[20] = {0};
    uint32_t clock = 0;      ///< The live time. Set it to move time forward.
    uint32_t tick = 0;       ///< Added to clock on every read, to simulate time passing mid-scan.

    void configurePin(uint8_t, PinDirection) override { configured++; }
    bool readDigital(uint8_t) override { return false; }
    void writeDigital(uint8_t, bool) override {}
    uint16_t readAnalog(uint8_t) override { return 0; }
    void writePwm(uint8_t pin, uint8_t value) override { duty[pin] = value; }
    uint32_t readMillis() override { uint32_t t = clock; clock += tick; return t; }
};

/** @brief A component that records the time it sees on each scan. */
class TimeProbe : public HardwareComponent
{
public:
    uint32_t seen = 0;
    void CyclicLogic() override { seen = board->now(); }
};

/** @brief Waits in READY until it has been there for one second. */
class TimedReady : public Subsystem
{
public:
    using Subsystem::Subsystem;
protected:
    void Ready() override
    {
        if (timeInState() >= 1000)
            changeState(stateType::STARTING);
    }
};

/** @brief A component without pins that counts its calls. */
class Counter : public Component
{
public:
    int cycles = 0;
    int initialized = 0;
    void CyclicLogic() override { cycles++; }
    void Initialize() override { initialized++; }
};

/** @brief Run a whole tree, then check that the LED shows orange on pins 9-11. */
static void assertLedWorks(FakeBoard& board, CyclicFB& top, Led& led)
{
    top.Initialize();
    led.setColor(Color::Orange);
    top.CyclicLogic();

    TEST_ASSERT_EQUAL(3, board.configured);
    TEST_ASSERT_EQUAL(255, board.duty[9]);
    TEST_ASSERT_EQUAL(165, board.duty[10]);
    TEST_ASSERT_EQUAL(0, board.duty[11]);
}

void setUp() {}
void tearDown() {}

void test_led_without_board_writes_nothing()
{
    Led led(9, 10, 11);
    led.Initialize();
    led.setColor(Color::White);
    led.CyclicLogic();   // goes to the NullBoard, which must not crash
    TEST_PASS();
}

void test_named_colors()
{
    Rgb orange = toRgb(Color::Orange);
    TEST_ASSERT_EQUAL(255, orange.Red);
    TEST_ASSERT_EQUAL(165, orange.Green);
    TEST_ASSERT_EQUAL(0, orange.Blue);

    FakeBoard board;
    Subsystem lights(board);
    Led led(9, 10, 11, Color::Purple);   // a named color in the constructor
    lights.registerComponent(led);
    lights.Initialize();
    lights.CyclicLogic();
    TEST_ASSERT_EQUAL(128, board.duty[9]);
    TEST_ASSERT_EQUAL(0, board.duty[10]);
    TEST_ASSERT_EQUAL(128, board.duty[11]);
}

void test_component_name_is_optional()
{
    Counter unnamed;
    Counter named;
    named.name = "Status LED";
    TEST_ASSERT_NULL(unnamed.name);
    TEST_ASSERT_EQUAL_STRING("Status LED", named.name);
}

void test_subsystem_registered_top_down()
{
    FakeBoard board;
    Subsystem lights(board);
    Led led(9, 10, 11);
    lights.registerComponent(led);
    assertLedWorks(board, lights, led);
}

void test_subsystem_gets_board_after_registering()
{
    FakeBoard board;
    Subsystem lights;
    Led led(9, 10, 11);
    lights.registerComponent(led);
    lights.setMicrocontroller(board);
    assertLedWorks(board, lights, led);
}

void test_machine_registered_top_down()
{
    FakeBoard board;
    Machine machine(board);
    Subsystem lights;
    Led led(9, 10, 11);
    machine.registerSubsystem(lights);
    lights.registerComponent(led);
    assertLedWorks(board, machine, led);
}

void test_machine_registered_bottom_up()
{
    FakeBoard board;
    Machine machine(board);
    Subsystem lights;
    Led led(9, 10, 11);
    lights.registerComponent(led);
    machine.registerSubsystem(lights);
    assertLedWorks(board, machine, led);
}

void test_machine_gets_board_last()
{
    FakeBoard board;
    NullBoard none;
    Machine machine(none);
    Subsystem lights;
    Led led(9, 10, 11);
    lights.registerComponent(led);
    machine.registerSubsystem(lights);
    machine.setMicrocontroller(board);
    assertLedWorks(board, machine, led);
}

void test_component_registered_on_machine()
{
    FakeBoard board;
    Machine machine(board);
    Led led(9, 10, 11);
    machine.registerComponent(led);
    assertLedWorks(board, machine, led);
}

void test_logical_component_runs()
{
    FakeBoard board;
    Subsystem lights(board);
    Counter counter;
    lights.registerComponent(counter);
    lights.Initialize();
    lights.CyclicLogic();
    lights.CyclicLogic();
    TEST_ASSERT_EQUAL(1, counter.initialized);
    TEST_ASSERT_EQUAL(2, counter.cycles);
}

void test_full_subsystem_rejects_component()
{
    Subsystem lights;
    Counter counters[MAX_NUMBER_OF_COMPONENTS + 1];
    for (int i = 0; i < MAX_NUMBER_OF_COMPONENTS; i++)
        TEST_ASSERT_TRUE(lights.registerComponent(counters[i]));
    TEST_ASSERT_FALSE(lights.registerComponent(counters[MAX_NUMBER_OF_COMPONENTS]));
}

void test_full_machine_rejects_subsystem()
{
    NullBoard none;
    Machine machine(none);
    Subsystem subsystems[MAX_NUMBER_OF_SUBSYSTEMS + 1];
    for (int i = 0; i < MAX_NUMBER_OF_SUBSYSTEMS; i++)
        TEST_ASSERT_TRUE(machine.registerSubsystem(subsystems[i]));
    TEST_ASSERT_FALSE(machine.registerSubsystem(subsystems[MAX_NUMBER_OF_SUBSYSTEMS]));
}

void test_default_states_reach_execute()
{
    StateMachine machine;
    for (int i = 0; i < 10; i++)
        machine.CyclicLogic();
    TEST_ASSERT_EQUAL(stateType::EXECUTE, machine.getCurrentState());
}

/** @brief Takes three cycles to finish STARTING. */
class SlowStart : public StateMachine
{
public:
    int startingCycles = 0;
protected:
    void Starting() override
    {
        if (++startingCycles == 3)
            _TaskComplete = true;
    }
};

void test_slow_starting_waits()
{
    SlowStart machine;
    for (int i = 0; i < 20; i++)
        machine.CyclicLogic();
    TEST_ASSERT_EQUAL(3, machine.startingCycles);
    TEST_ASSERT_EQUAL(stateType::EXECUTE, machine.getCurrentState());
}

void test_stop_from_execute()
{
    StateMachine machine;
    for (int i = 0; i < 10; i++)
        machine.CyclicLogic();
    machine.changeState(stateType::STOP);
    machine.CyclicLogic();
    TEST_ASSERT_EQUAL(stateType::STOP, machine.getCurrentState());
}

void test_stop_from_ready()
{
    StateMachine machine;
    machine.CyclicLogic();   // STOP -> RESETTING
    machine.CyclicLogic();   // RESETTING -> READY
    TEST_ASSERT_EQUAL(stateType::READY, machine.getCurrentState());

    // The default Ready() requests STARTING on every scan. A stop request from
    // outside must still win.
    machine.changeState(stateType::STOP);
    machine.CyclicLogic();
    TEST_ASSERT_EQUAL(stateType::STOP, machine.getCurrentState());
}

// ---- Timer ----

void test_timer_stopped_is_never_done()
{
    Timer timer(50);
    TEST_ASSERT_FALSE(timer.isRunning());
    TEST_ASSERT_EQUAL_UINT32(0, timer.elapsed(1000));
    TEST_ASSERT_FALSE(timer.done(1000));
}

void test_timer_done_at_preset()
{
    Timer timer(50);
    timer.start(100);
    TEST_ASSERT_EQUAL_UINT32(49, timer.elapsed(149));
    TEST_ASSERT_FALSE(timer.done(149));
    TEST_ASSERT_TRUE(timer.done(150));

    timer.stop();
    TEST_ASSERT_FALSE(timer.done(200));
}

void test_timer_survives_clock_wrap()
{
    Timer timer(32);
    timer.start(0xFFFFFFF0);                       // 16 ms before the clock wraps
    TEST_ASSERT_EQUAL_UINT32(32, timer.elapsed(0x10)); // 16 ms after it wraps
    TEST_ASSERT_TRUE(timer.done(0x10));
}

void test_timer_update_works_like_ton()
{
    Timer debounce(20);
    TEST_ASSERT_FALSE(debounce.update(false, 0));
    TEST_ASSERT_FALSE(debounce.update(true, 100));   // input rises: starts timing
    TEST_ASSERT_FALSE(debounce.update(true, 119));
    TEST_ASSERT_TRUE(debounce.update(true, 120));    // held for the preset
    TEST_ASSERT_FALSE(debounce.update(false, 121));  // input falls: resets
    TEST_ASSERT_FALSE(debounce.update(true, 130));   // starts again from 130
    TEST_ASSERT_TRUE(debounce.update(true, 150));
}

// ---- Clock ----

void test_null_board_clock_stays_at_zero()
{
    NullBoard board;
    board.latchTime();
    TEST_ASSERT_EQUAL_UINT32(0, board.now());
}

void test_now_changes_only_when_latched()
{
    FakeBoard board;
    board.clock = 500;
    board.latchTime();
    board.clock = 900;
    TEST_ASSERT_EQUAL_UINT32(500, board.now());
    board.latchTime();
    TEST_ASSERT_EQUAL_UINT32(900, board.now());
}

void test_whole_tree_shares_one_time_per_scan()
{
    FakeBoard board;
    board.clock = 1000;
    board.tick = 7;   // every read of the live clock moves it on by 7 ms

    Machine machine(board);
    Subsystem first, second;
    TimeProbe inFirst, inSecond, onMachine;
    first.registerComponent(inFirst);
    second.registerComponent(inSecond);
    machine.registerSubsystem(first);
    machine.registerSubsystem(second);
    machine.registerComponent(onMachine);
    machine.Initialize();

    machine.CyclicLogic();
    TEST_ASSERT_EQUAL_UINT32(1000, inFirst.seen);   // one latch for the whole scan
    TEST_ASSERT_EQUAL_UINT32(1000, inSecond.seen);
    TEST_ASSERT_EQUAL_UINT32(1000, onMachine.seen);

    machine.CyclicLogic();
    TEST_ASSERT_EQUAL_UINT32(1007, inFirst.seen);   // the next scan gets a new time
    TEST_ASSERT_EQUAL_UINT32(1007, inSecond.seen);
    TEST_ASSERT_EQUAL_UINT32(1007, onMachine.seen);
}

void test_subsystem_on_its_own_latches_the_clock()
{
    FakeBoard board;
    board.clock = 42;
    Subsystem lights(board);
    TimeProbe probe;
    lights.registerComponent(probe);
    lights.Initialize();
    lights.CyclicLogic();
    TEST_ASSERT_EQUAL_UINT32(42, probe.seen);
}

// ---- State timer ----

void test_state_waits_for_its_time()
{
    FakeBoard board;
    TimedReady machine(board);
    machine.Initialize();

    machine.CyclicLogic();   // t = 0: STOP -> RESETTING
    machine.CyclicLogic();   // t = 0: RESETTING -> READY
    TEST_ASSERT_EQUAL(stateType::READY, machine.getCurrentState());

    board.clock = 999;
    machine.CyclicLogic();
    TEST_ASSERT_EQUAL(stateType::READY, machine.getCurrentState());
    TEST_ASSERT_EQUAL_UINT32(999, machine.timeInState());

    board.clock = 1000;
    machine.CyclicLogic();   // one second in READY: requests STARTING and moves
    TEST_ASSERT_EQUAL(stateType::STARTING, machine.getCurrentState());
    TEST_ASSERT_EQUAL_UINT32(0, machine.timeInState());   // restarted on the change
}

void test_state_timer_counts_from_entering_the_state()
{
    FakeBoard board;
    board.clock = 5000;      // the board has been on for a while
    TimedReady machine(board);
    machine.Initialize();

    machine.CyclicLogic();   // STOP -> RESETTING at 5000
    board.clock = 5300;
    machine.CyclicLogic();   // RESETTING -> READY at 5300
    TEST_ASSERT_EQUAL_UINT32(0, machine.timeInState());

    board.clock = 6299;
    machine.CyclicLogic();
    TEST_ASSERT_EQUAL(stateType::READY, machine.getCurrentState());   // only 999 ms in READY

    board.clock = 6300;
    machine.CyclicLogic();
    TEST_ASSERT_EQUAL(stateType::STARTING, machine.getCurrentState());
}

void test_state_timer_never_finishes_on_null_board()
{
    TimedReady machine;      // no board: the clock stays at 0
    for (int i = 0; i < 20; i++)
        machine.CyclicLogic();
    TEST_ASSERT_EQUAL(stateType::READY, machine.getCurrentState());
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_led_without_board_writes_nothing);
    RUN_TEST(test_named_colors);
    RUN_TEST(test_component_name_is_optional);
    RUN_TEST(test_subsystem_registered_top_down);
    RUN_TEST(test_subsystem_gets_board_after_registering);
    RUN_TEST(test_machine_registered_top_down);
    RUN_TEST(test_machine_registered_bottom_up);
    RUN_TEST(test_machine_gets_board_last);
    RUN_TEST(test_component_registered_on_machine);
    RUN_TEST(test_logical_component_runs);
    RUN_TEST(test_full_subsystem_rejects_component);
    RUN_TEST(test_full_machine_rejects_subsystem);
    RUN_TEST(test_default_states_reach_execute);
    RUN_TEST(test_slow_starting_waits);
    RUN_TEST(test_stop_from_execute);
    RUN_TEST(test_stop_from_ready);
    RUN_TEST(test_timer_stopped_is_never_done);
    RUN_TEST(test_timer_done_at_preset);
    RUN_TEST(test_timer_survives_clock_wrap);
    RUN_TEST(test_timer_update_works_like_ton);
    RUN_TEST(test_null_board_clock_stays_at_zero);
    RUN_TEST(test_now_changes_only_when_latched);
    RUN_TEST(test_whole_tree_shares_one_time_per_scan);
    RUN_TEST(test_subsystem_on_its_own_latches_the_clock);
    RUN_TEST(test_state_waits_for_its_time);
    RUN_TEST(test_state_timer_counts_from_entering_the_state);
    RUN_TEST(test_state_timer_never_finishes_on_null_board);
    return UNITY_END();
}
