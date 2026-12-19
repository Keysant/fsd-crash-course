# fsd-crash-course

My crash course for the McGill Formula Electric Driverless firmware task, winter break 2026–27.
Goal: write and unit-test the Autonomous System (AS) state machine in C++ on my laptop, then run it on STM32 + FreeRTOS.

## Structure
One folder per module, for example `module-01/ex1-hello-team.c`. Every exercise is code I wrote and ran myself with `gcc -Wall`.

| Part | Modules | Topics |
|---|---|---|
| 1. C | 1–9 | printf, control flow, functions, arrays, pointers, structs, bit manipulation, volatile |
| 2. C++ | 10–11 | classes, extern "C" wrappers |
| 3. The real task | 12–13 | AS states from the rulebook, state machine with unit tests |
| 4. STM32 + RTOS | 14–15 | CubeIDE setup, FreeRTOS task |

## What I learned
(One line per module, added as I go.)
## In module 0 I learned how to set things up and get working, the basics behind all the tools I use to create things
