#include "as_names.h"

const char *as_state_name(int s)
{
    switch (s)
    {
        case 0:
            return "AS Off";
        case 1:
            return "AS Ready";
        case 2:
            return "AS Driving";
        case 3:
            return "AS Emergency";
        case 4:
            return "AS Finished";
        default:
            return "Unknown";
    }
}
