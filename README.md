# Embedded Matti Utility Library

**Platformonafhankelijke, compacte en modulaire C-library voor embedded projecten**

Deze library biedt **generieke, herbruikbare functies** voor microcontroller-projecten, zonder dat er een volledige HAL of complex framework nodig is. Het doel is om een **portable toolbox** te hebben die in vrijwel elk project bruikbaar is en eenvoudig in C++ kan worden gebruikt.

---

## Features

* **Modulair en lichtgewicht** – kleine headers en source-bestanden, makkelijk te integreren.
* **Platformonafhankelijk** – geen registers, geen hardware-specifieke code.
* **C en C++ compatibel** – met `extern "C"` voor headers.
* **Zero dynamic memory** – volledig statisch, geschikt voor embedded systemen.
* **Kernfunctionaliteit** die in bijna elk project van pas komt:

  * Ringbuffers, queues en stacks
  * Timing- en delay helpers
  * Math- en bitmanipulatie functies
  * Logging en assert macros
  * CRC / checksum functies
  * Safe memory- en string-helpers
  * Kleine datastructuren en misc utilities

---

## Module Overzicht

| Module             | Functionaliteit                                                              |
| ------------------ | ---------------------------------------------------------------------------- |
| `utils_math`       | Clamp, min/max, abs, sign, lerp, map, bitmanipulatie, saturating arithmetic  |
| `utils_ringbuffer` | Ringbuffer/circular queue implementatie, push/pop/peek                       |
| `utils_timer`      | Timer abstraction, timeout checkers, periodic tasks, debounce helper         |
| `utils_log`        | Logging macros (`LOG_INFO`, `LOG_WARN`, `LOG_ERROR`), assert macros          |
| `utils_crc`        | CRC8 / CRC16 / CRC32, checksum functies                                      |
| `utils_memory`     | Safe memory functions, string helpers, integer ↔ string conversions          |
| `utils_misc`       | Boolean/flag helpers, array helpers, pseudo-random generator, static asserts |

---

## Installation

Kopieer de map `include/` en `src/` naar je project:

```
my_project/
├─ src/
├─ include/
│   └─ utils_math.h
│   └─ ...
└─ main.c
```

Voeg de source-bestanden toe aan je build-systeem of Makefile.

---

## Gebruik

### Voorbeeld: Ringbuffer

```c
#include "utils_ringbuffer.h"

#define BUFFER_SIZE 16
uint8_t buffer_data[BUFFER_SIZE];
ringbuffer_t rb;

int main(void) {
    ringbuffer_init(&rb, buffer_data, BUFFER_SIZE);

    ringbuffer_push(&rb, 42);
    uint8_t val;
    if(ringbuffer_pop(&rb, &val)) {
        LOG_INFO("Value popped from ringbuffer");
    }
}
```

### Voorbeeld: Timer

```c
#include "utils_timer.h"

uint32_t timer;

int main(void) {
    timer_start(&timer);

    while(1) {
        if(timer_elapsed(&timer, 1000)) {
            LOG_INFO("1 second elapsed");
            timer_start(&timer); // reset timer
        }
    }
}
```

---

## Logging

De library gebruikt **abstracte logging** via een extern function pointer. Je kunt zelf definiëren waar de output heen gaat (UART, SWO, printf, etc.):

```c
extern void log_output(const char* msg);
```

---

## C++ Compatibiliteit

Alle headers zijn compatibel met C++ via:

```c
#ifdef __cplusplus
extern "C" {
#endif

// functie prototypes

#ifdef __cplusplus
}
#endif
```
