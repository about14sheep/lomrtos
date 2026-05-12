#include <inttypes.h>
#include <stdbool.h>
#include "../../include/LomRTOS.h"

#define PIN(bank, num) ((((bank) - 'A') << 8) | (num))
#define PINNO(pin) (pin & 255)
#define PINBANK(pin) (pin >> 8)

extern void SVC_Handler(void);
extern void PendSV_Handler(void);
extern void SysTick_Handler(void);

struct rcc {
  volatile uint32_t CR, PLLCFGR, CFGR, CIR, AHB1RSTR, AHB2RSTR, AHB3RSTR,
      RESERVED0, APB1RSTR, APB2RSTR, RESERVED1[2], AHB1ENR, AHB2ENR, AHB3ENR,
      RESERVED2, APB1ENR, APB2ENR, RESERVED3[2], AHB1LPENR, AHB2LPENR,
      AHB3LPENR, RESERVED4, APB1LPENR, APB2LPENR, RESERVED5[2], BDCR, CSR,
      RESERVED6[2], SSCGR, PLLI2SCFGR;
};
#define RCC ((struct rcc *) 0x40023800)

struct gpio {
  volatile uint32_t MODER, OTYPER, OSPEEDR, PUPDR, IDR, ODR, BSRR, LCKR, AFR[2];
};
#define GPIO(bank) ((struct gpio *) (0x40020000 + 0x400 * (bank)))

// Enum values are per datasheet: 0, 1, 2, 3
enum { GPIO_MODE_INPUT, GPIO_MODE_OUTPUT, GPIO_MODE_AF, GPIO_MODE_ANALOG };

static inline void gpio_set_mode(uint16_t pin, uint8_t mode) {
  struct gpio *gpio = GPIO(PINBANK(pin));  // GPIO bank
  int n = PINNO(pin);                      // Pin number
  gpio->MODER &= ~(3U << (n * 2));         // Clear existing setting
  gpio->MODER |= (mode & 3U) << (n * 2);   // Set new mode
}

static inline void gpio_write(uint16_t pin, bool val) {
  struct gpio *gpio = GPIO(PINBANK(pin));
  gpio->BSRR = (1U << PINNO(pin)) << (val ? 0 : 16);
}

void blink_task(void *arg) {
  (void)arg; // Unused parameter
  uint16_t led = PIN('B', 7); // Blue LED
  RCC->AHB1ENR |= BIT(PINBANK(led)); // Enable GPIO clock for LED
  gpio_set_mode(led, GPIO_MODE_OUTPUT); // Set blue LED to output mode
  for (;;) {
    gpio_write(led, true);
    lom_delay(500); // Delay for 500ms
    gpio_write(led, false);
    lom_delay(500); // Delay for 500ms
  }
}

void blink_test2(void *arg) {
  (void)arg; // Unused parameter
  uint16_t led = PIN('B', 0); // Green LED
  RCC->AHB1ENR |= BIT(PINBANK(led)); // Enable GPIO clock for LED
  gpio_set_mode(led, GPIO_MODE_OUTPUT); // Set red LED to output mode
  for (;;) {
    gpio_write(led, true);
    lom_delay(1000); // Delay for 1 second
    gpio_write(led, false);
    lom_delay(1000); // Delay for 1 second
  }
}

void blink_test3(void *arg) {
  (void)arg; // Unused parameter
  uint16_t led = PIN('B', 14); // Red LED
  RCC->AHB1ENR |= BIT(PINBANK(led)); // Enable GPIO clock for LED
  gpio_set_mode(led, GPIO_MODE_OUTPUT); // Set red LED to output mode
  for (;;) {
    gpio_write(led, true);
    lom_delay(250); // Delay for 1 second
    gpio_write(led, false);
    lom_delay(250); // Delay for 1 second
  }
}

void HardFault_Handler(void) {
    uint16_t red = PIN('B', 14);
    RCC->AHB1ENR |= BIT(PINBANK(red));
    gpio_set_mode(red, GPIO_MODE_OUTPUT);
    gpio_write(red, true); // Turn on red LED to indicate hard fault
}

int main(void) {
  lom_task_create(blink_task, NULL); // Create blinking task
  lom_task_create(blink_test2, NULL); // Create second blinking task
  lom_task_create(blink_test3, NULL); // Create third blinking task
  lom_start(16000000); // Start RTOS with 16MHz CPU frequency
  return 0;
}

// Startup code
__attribute__((naked, noreturn)) void _reset(void) {          //naked=don't generate prologue/epilogue  //noreturn=it will never exit
  // memset .bss to zero, and copy .data section to RAM region
  extern long _sbss, _ebss, _sdata, _edata, _sidata;          //linker symbols declared in the .ld file
  for (long *dst = &_sbss; dst < &_ebss; dst++) *dst = 0;
  for (long *dst = &_sdata, *src = &_sidata; dst < &_edata;) *dst++ = *src++;

  main();             // Call main()
  for (;;) (void) 0;  // Infinite loop in the case if main() returns
}

extern void _estack(void);  // Defined in link.ld

// 16 standard and 91 STM32-specific handlers
__attribute__((section(".vectors"))) void (*const tab[16 + 91])(void) = {
    _estack,        // 0
    _reset,         // 1
    0,              // 2  NMI
    HardFault_Handler,              // 3  HardFault
    0,              // 4  MemManage
    0,              // 5  BusFault
    0,              // 6  UsageFault
    0, 0, 0, 0,     // 7-10 reserved
    SVC_Handler,    // 11 SVCall
    0,              // 12 DebugMon
    0,              // 13 reserved
    PendSV_Handler, // 14 PendSV
    SysTick_Handler // 15 SysTick
};

