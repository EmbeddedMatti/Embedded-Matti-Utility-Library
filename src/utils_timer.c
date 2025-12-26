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