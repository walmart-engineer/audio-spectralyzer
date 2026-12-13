#ifndef UART_H
#define UART_H

#include <stdint.h>
#include "config.h"
#include "stm32f303xc.h"

void uart_init(uint32_t baud_rate);
void uart_send_char(uint8_t payload);
void uart_send_newline();

#endif