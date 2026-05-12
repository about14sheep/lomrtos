#pragma once
#include <stdint.h>
#include <stddef.h>

#define LOM_MAX_TASKS 8
#define LOM_STACK_SIZE 256
#define BIT(x) (1UL << (x))

typedef void (*TaskFunction_t)(void*);

typedef enum {
  TASK_READY,
  TASK_RUNNING,
  TASK_BLOCKED
} task_state_t;

typedef struct {
  uint32_t *sp;
  uint32_t stack[LOM_STACK_SIZE];
  TaskFunction_t fn;
  void *arg;
  task_state_t state;
  uint32_t delay; // Ticks until task becomes ready
} tcb_t;

extern tcb_t *pxCurrentTCB;
uint32_t lom_get_current_task_sp(void);
void lom_tick(void);
void lom_switch_context(void);
void lom_task_create(TaskFunction_t fn, void *arg);
void lom_start(uint32_t cpu_freq);
void lom_delay(uint32_t ms);
