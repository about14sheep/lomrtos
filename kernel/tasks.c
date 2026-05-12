#include "LomRTOS.h"
#include "../portable/ARM_CM4F/port.h"

static tcb_t tasks[LOM_MAX_TASKS];
static uint32_t task_count = 0;
static uint32_t current_task_index = 0;
tcb_t *pxCurrentTCB = NULL; // Current task control block

uint32_t lom_get_current_task_sp(void) {
  return (uint32_t)tasks[0].sp; // Return current task's stack pointer
}

static void idle(void *p) {
  (void)p; // Unused parameter
  for (;;) {
    // __WFI();
  }
}

void rtos_stack_init(tcb_t *tcb) {
    volatile uint32_t *pxTopOfStack = &tcb->stack[LOM_STACK_SIZE - 1];
    // I took this straight from the FreeRTOS ARM Cortex-M4F port.

    /* Simulate the stack frame as it would be created by a context switch interrupt. */
    pxTopOfStack--;

    *pxTopOfStack = 0x01000000;                              /* xPSR */
    pxTopOfStack--;
    *pxTopOfStack = ((uint32_t)tcb->fn) & 0xfffffffeUL;     /* PC - mask bit 0 */
    pxTopOfStack--;
    *pxTopOfStack = (uint32_t)0xFFFFFFFD;                   /* LR */

    /* Save code space by skipping register initialisation. */
    pxTopOfStack -= 5;                                       /* R12, R3, R2, R1 */
    *pxTopOfStack = (uint32_t)tcb->arg;                      /* R0 */

    /* A save method is being used that requires each task to maintain its
     * own exec return value. */
    pxTopOfStack--;
    *pxTopOfStack = 0xFFFFFFFD;                              /* EXC_RETURN */

    pxTopOfStack -= 8;                                       /* R11, R10, R9, R8, R7, R6, R5, R4 */

    tcb->sp = (uint32_t *)(pxTopOfStack);
}

void lom_task_create(TaskFunction_t fn, void *arg) {
  tcb_t *tcb = &tasks[task_count++];
  tcb->fn = fn;
  tcb->arg = arg;
  tcb->state = TASK_READY;
  tcb->delay = 0;
  rtos_stack_init(tcb);
}

void lom_delay(uint32_t ms) {
  pxCurrentTCB->delay = ms;
  pxCurrentTCB->state = TASK_BLOCKED;
  port_set_pendsv(); // Trigger context switch to allow other tasks to run
}

void lom_tick(void) {
  for(uint32_t i = 0; i < task_count; i++) {
    if(tasks[i].state == TASK_BLOCKED) {
      if(--tasks[i].delay == 0) {
        tasks[i].state = TASK_READY;
      }
    }
  }

  port_set_pendsv(); // Trigger context switch to allow ready tasks to run
}

void lom_switch_context(void) {
  uint32_t current = current_task_index;
  uint32_t next = (current + 1) % task_count;
  while(tasks[next].state != TASK_READY) {
    next = (next + 1) % task_count;
  }

  current_task_index = next;
  pxCurrentTCB = &tasks[next];
}

void lom_start(uint32_t cpu_freq) {
  // Create idle task
  lom_task_create(idle, NULL);
  pxCurrentTCB = &tasks[0]; // Set current task to idle
  current_task_index = 0;
  port_systick_init(cpu_freq); // Initialize SysTick timer for system ticks
  port_start_first_task(); // Start the first task (idle)
}

