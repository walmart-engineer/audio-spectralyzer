#include "uart.h"

void uart_init(uint32_t baud_rate){

    // GPIO Init

    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;
    (void)RCC->AHBENR;

    // 2. Set PC4 mode to Alternate Function (0b10 in MODER4 [bits 9:8])
    GPIOC->MODER &= ~(GPIO_MODER_MODER4_Msk);
    GPIOC->MODER |= (0x2U << GPIO_MODER_MODER4_Pos);

    // 3. Set output type to Push-Pull (0) and high output speed (0b11)
    GPIOC->OTYPER &= ~(1U << 4U);
    GPIOC->OSPEEDR &= ~(0x3U << (4U * 2U));
    GPIOC->OSPEEDR |=  (0x3U << (4U * 2U));

    // 5. Select AF7 for USART1_TX on PC4 (AFR[0] is AFRL; AFRL4 is bits 19:16)
    GPIOC->AFR[0] &= ~(GPIO_AFRL_AFRL4_Msk);
    GPIOC->AFR[0] |= (0x7U << GPIO_AFRL_AFRL4_Pos);


    // USART init
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    (void) RCC->APB2ENR;

    uint16_t br = SYS_CLK / baud_rate;

    //USART1->CR2 &= ~USART_CR1_M;
    USART1->BRR = br;
    //USART1->CR2 &= !USART_CR2_STOP;
    USART1->CR1 |= USART_CR1_UE;

}



void uart_send_char(uint8_t payload){

    USART1->CR1 |= USART_CR1_TE;

    while(!(USART1->ISR & USART_ISR_TXE)){} // waiting for TXE before transmitting a frame

    USART1->TDR = payload;

    while(!(USART1->ISR & USART_ISR_TC)){} // waiting for TC for the end of the transmission

}

void uart_send_newline(){
    uart_send_char('\r');
    uart_send_char('\n');
}