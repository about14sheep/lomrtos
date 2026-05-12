# LomRTOS

A bare metal RTOS for ARM Cortex-M4 built from scratch.

## Why have I done this?
I wanted to learn how to write bare metal embedded software so I could make a simple KVM switch for cheap.
I started with [this turorial](https://github.com/cpq/bare-metal-programming-guide/tree/main) and then looked at FreeRTOS.
FreeRTOS had too many big words and crazy names functions that I didn't understand so I decided to... just write my own?
The Assembly code is straight out of FreeRTOS as well. As I continue to learn I will be able to update it, but for the projects I have in mind, but this will work for the KVM switch.

## Features
- Round robin task scheduler
- Delay/blocking with SysTick
- Context switching via PendSV/SVC 

## TODO
- Add mutexes/semaphores/queues when needed

## Projects
- Simple KVM switch
- - I am currently working off a laptop, and I cannot stand it. I also cannot stand constantly plugging in monitors and keyboards. I want a simply KVM switch so I can toggle between this and another computer proper tools.
- Garage car aligner thing
- - I want something to tell me when my car is in the perfect spot in the garage.
- Air quality monitor
- - Monitor the air quality in my home.

## Supported Hardware
- STM32F439ZI (Nucleo-144)

## Usage
See `tests/blinky/` for example.
