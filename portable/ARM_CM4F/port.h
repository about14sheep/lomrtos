#pragma once
#include <stdint.h>

void port_set_pendsv(void);
void port_systick_init(uint32_t cpu_freq);
void port_start_first_task(void);

void SysTick_Handler(void);
void PendSV_Handler(void);
void SVC_Handler(void);
