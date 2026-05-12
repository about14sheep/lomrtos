#include "LomRTOS.h"
#include "port.h"
#include <stdint.h>
#include <stdbool.h>

void SysTick_Handler(void) {
  lom_tick(); // Update task delays and trigger context switch if needed
}

void port_set_pendsv(void) {
  *((volatile uint32_t *) 0xE000ED04) = (1UL << 28); // Set PendSV bit to trigger context switch
}

void port_systick_init(uint32_t cpu_freq) {
  volatile uint32_t *CTRL = (volatile uint32_t *) 0xE000E010;
  volatile uint32_t *LOAD = (volatile uint32_t *) 0xE000E014;
  volatile uint32_t *VAL = (volatile uint32_t *) 0xE000E018;
  volatile uint32_t *SHPR3 = (volatile uint32_t *) 0xE000ED20;

  // set PendSV and SysTick to lowest priority (0xFF)
  *SHPR3 |= (0xFFUL << 16);  // PendSV priority
  *SHPR3 |= (0xFFUL << 24);  // SysTick priority
  *LOAD = (cpu_freq / 1000) - 1; // Set reload for 1ms tick
  *VAL = 0; // Clear current value
  *CTRL = BIT(0) | BIT(2); // Enable SysTick with processor clock and interrupts
}

__attribute__((naked)) void PendSV_Handler(void) {
  __asm volatile (
    "MRS R0, PSP\n"          // Get current process stack pointer
    "STMDB R0!, {R4-R11, R14}\n" // Save R4-R11 on process stack
    "LDR R3, =pxCurrentTCB\n"
    "LDR R2, [R3]\n"
    "STR R0, [R2]\n"         // Save updated stack pointer in TCB
    "BL lom_switch_context\n" // Select next task (sets pxCurrentTCB)
    "LDR R3, =pxCurrentTCB\n"
    "LDR R2, [R3]\n"
    "LDR R0, [R2]\n"         // Load next task's stack pointer from TCB
    "LDMIA R0!, {R4-R11, R14}\n" // Restore R4-R11 from process stack
    "MSR PSP, R0\n"          // Update process stack pointer
    "BX R14\n"               // Return from exception
  );
}

__attribute__((naked)) void SVC_Handler(void) {
    __asm volatile (
        "ldr r3, =pxCurrentTCB      \n"
        "ldr r1, [r3]               \n"
        "ldr r0, [r1]               \n"
        "ldmia r0!, {r4-r11, r14}   \n"
        "msr psp, r0                \n"
        "isb                        \n"
        "mov r0, #0                 \n"
        "msr basepri, r0            \n"
        "ldr r0, =0xE000E010        \n"  // SysTick CTRL
        "ldr r1, [r0]               \n"
        "orr r1, r1, #2             \n"  // set BIT(1) = interrupt enable
        "str r1, [r0]               \n"
        "bx r14                     \n"
    );
}

__attribute__((naked)) void port_start_first_task(void) {
    __asm volatile (
        "LDR R0, =0xE000ED08\n"
        "LDR R0, [R0]\n"
        "LDR R0, [R0]\n"
        "MSR MSP, R0\n"
        // set PSP to valid address before switching to it
        "LDR R0, =pxCurrentTCB\n"  // get pxCurrentTCB
        "LDR R0, [R0]\n"           // dereference to get TCB
        "LDR R0, [R0]\n"           // get sp from TCB
        "MSR PSP, R0\n"            // set PSP to task stack
        // now safe to switch to PSP
        "MRS R0, CONTROL\n"
        "ORR R0, R0, #2\n"
        "MSR CONTROL, R0\n"
        "ISB\n"
        "CPSIE I\n"
        "CPSIE F\n"
        "DSB\n"
        "ISB\n"
        "SVC 0\n"
        "NOP\n"
    );
}
