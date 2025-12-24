#include "utils_timer.h"

/* Check if period elapsed (overflow-safe) */
bool timer_elapsed(tick_t start, tick_t now, tick_t period) {
    return (tick_t)(now - start) >= period;
}

/* Periodic timer helper */
bool timer_periodic(tick_t *last, tick_t now, tick_t period) {
    if ((tick_t)(now - *last) >= period) {
        *last = now;
        return true;
    }
    return false;
}

/* Debounce helper */
bool timer_debounce(tick_t *state_time,
                    bool last_stable_state,
                    bool input,
                    tick_t now,
                    tick_t debounce)
{
    if (input != last_stable_state) {
        *state_time = now;   // reset timer
        return false;        // not yet stable
    }

    return (tick_t)(now - *state_time) >= debounce;
}