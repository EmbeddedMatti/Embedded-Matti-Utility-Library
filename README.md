# Embedded Matti Utility Library

    **Platform-independent, compact, and modular C library for embedded projects**

    This library provides **generic, reusable functions** for microcontroller projects, without requiring a full HAL or a complex framework. The goal is to have a **portable toolbox** that can be used in virtually any project and is easy to use from C++ as well.

    ---

## Features

    * **Modular and lightweight** – small headers and source files, easy to integrate.
    * **Platform-independent** – no registers, no hardware-specific code.
    * **C and C++ compatible** – uses `extern "C"` in headers.
    * **Zero dynamic memory** – fully static, suitable for embedded systems.
    * **Core functionality** useful in almost every project:
      * Ring buffers, queues, and stacks
      * Timing and delay helpers
      * Math and bit manipulation functions
      * Logging and assert macros
      * CRC / checksum functions
      * Safe memory and string helpers
      * Small data structures and misc utilities

    ---

## Module Overview

    | Module             | Functionality                                                                |
    | ------------------ | ----------------------------------------------------------------------------- |
    | `utils_math`       | Clamp, min/max, abs, sign, lerp, map, bit manipulation, saturating arithmetic |
    | `utils_ringbuffer` | Ring buffer / circular queue implementation, push/pop/peek                    |
    | `utils_timer`      | Timer abstraction, timeout checkers, periodic tasks                           |
    | `utils_log`        | Logging macros (`LOG_INFO`, `LOG_WARN`, `LOG_ERROR`), assert macros           |
    | `utils_crc`        | CRC8 / CRC16 / CRC32, checksum functions                                      |
    | `utils_memory`     | Safe memory functions, string helpers, integer <-> string conversions          |
    | `utils_misc`       | Boolean/flag helpers, array helpers, pseudo-random generator, static asserts  |

    ---

## Installation

    Copy the `include/` and `src/` folders into your project:

    ```
    my_project/
    ├─ src/
    ├─ include/
    │   └─ utils_math.h
    │   └─ ...
    └─ main.c
    ```

    Add the source files to your build system or Makefile.

    ---

## Documentation

    Full API documentation, including usage examples for every module, is generated with Doxygen. To generate the documentation just run 'doxygen Doxyfile'.

    ---

## Logging

    The library uses **abstract logging** via an external function pointer. You define yourself where the output goes (UART, SWO, printf, etc.):

    ```c
    extern void log_output(const char* msg);
    ```

    ---

## C++ Compatibility

    All headers are C++ compatible via:

    ```c
#ifdef __cplusplus
    extern "C" {
#endif
    // function prototypes
#ifdef __cplusplus
    }
#endif
    ```

    ---

## License

    This project is licensed under the MIT License — see [LICENSE](LICENSE) for details. Feel free to fork and use it in your own projects.

## Development Notes
This library was designed and implemented by me, with AI assistance used for boilerplate code, documentation, and testing.

## Contributing

This is a personal portfolio project. I'm not actively reviewing or merging pull requests.

If you'd like to make changes, extend functionality, or use this code as a base for your own project, please **fork the repository** — that's exactly what the MIT license is for.

Bug reports via Issues are welcome for visibility, but there's no guarantee of a fix or response.
