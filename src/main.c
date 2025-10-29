#include "hw_stm32f103.h"
#include "modulLinkList.h"

void delay(volatile uint32_t time) {
    while (time--) __asm__("nop");
}

void uart_init(uint32_t baudrate) {
    RCC_APB2ENR |= IOPAEN | USART1EN;
    GPIOA_CRH &= ~(0xF << 4);
    GPIOA_CRH |= GPIO_PA9_config << 4;
    GPIOA_CRH &= ~(0xF << 8);
    GPIOA_CRH |= GPIO_PA10_config << 8;
    if (baudrate == 9600)
        USART1->BRR = 0x341;
    else
        USART1->BRR = 0x45;
    USART1->CR1 = (1 << 13) | (1 << 3) | (1 << 2);
}

void gui_byte(char c) {
    while (!(USART1->SR & UART_TXE));
    USART1->DR = c;
}

void gui_string(const char *str) {
    while (*str) gui_byte(*str++);
}

size_t my_strlen(const char *s) {
    size_t len = 0;
    while (*s++) len++;
    return len;
}

Queue uartQueue;

void oke_Queue(void) {
    while (!isEmptyQueue(&uartQueue)) {
        char *msg = (char *)dequeue(&uartQueue);
        gui_string(msg);
        gui_string("\r\n");
    }
}

int main(void) {
    uart_init(9600);
    initQueue(&uartQueue);
    char msg1[] = "cho tao";
    char msg2[] = "di ngu";
    char msg3[] = "uart nhe...";
    char msg4[] = "dung loi nua.";
    enqueue(&uartQueue, msg1, my_strlen(msg1) + 1);
    enqueue(&uartQueue, msg2, my_strlen(msg2) + 1);
    enqueue(&uartQueue, msg3, my_strlen(msg3) + 1);
    enqueue(&uartQueue, msg4, my_strlen(msg4) + 1);
    while (1) {
        oke_Queue();
        delay(800000);
    }
}
