#include <iostream>
#include "state_machine.hpp"

int main()
{
    std::cout << "AS state machine C++ port\n";

    // Short names so the table below fits on screen
    constexpr bool T = true;
    constexpr bool F = false;

    // The same run as the Full run in main.c, row_ms says how long each row lasts.
    // Columns are in the struct's field order.
    const Inputs run[] = {
        //asms armed ebs_ok res  go  msel mfin still ts
        { F,   T,    T,     F,   F,  F,   F,   F,    F },  // t=0 parked
        { T,   T,    T,     F,   F,  T,   F,   F,    T },  // t=1 ready
        { T,   T,    T,     F,   F,  T,   F,   F,    T },  // t=2 waiting
        { T,   T,    T,     F,   T,  T,   F,   F,    T },  // t=3 GO
        { T,   T,    T,     F,   F,  T,   F,   F,    T },  // t=4 driving
        { T,   T,    T,     F,   F,  T,   T,   F,    T },  // t=5 done, rolling
        { T,   T,    T,     F,   F,  T,   T,   T,    T },  // t=6 stopped
        { F,   T,    T,     F,   F,  F,   F,   T,    F },  // t=7 ASMS off
        { T,   T,    T,     F,   F,  T,   F,   T,    T },  // t=8 ready again
        { T,   T,    T,     T,   F,  T,   F,   T,    T },  // t=9 RES pressed
        { F,   T,    T,     T,   F,  F,   F,   T,    F },  // t=10 ASMS off
    };
    const int n = sizeof(run) / sizeof(run[0]);

    // Row 2 waits 5 s in AS Ready, so GO at t=3 is allowed (5 s rule)
    const uint32_t row_ms[] = {100, 100, 5000, 100, 100, 100, 100, 100, 100, 100, 100};

    StateMachine sm; // starts in AsState::Off
    std::cout << "\nFull run (as_next):\n";
    for (int t = 0; t < n; t++)
    {
        AsState before = sm.state();
        sm.update(run[t], row_ms[t]);
        if (sm.state() != before)
        {
            std::cout << "t=" << t << ": " << to_string(before) << " -> "
                      << to_string(sm.state()) << "\n";
        }
    }
    std::cout << "Final state: " << to_string(sm.state()) << "\n";
    return 0;
}
