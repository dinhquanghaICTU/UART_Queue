#ifndef __HW_STM32F103C8T6_H__
#define __HW_STM32F103C8T6_H__

#include <stdint.h>


static inline void setbit(volatile uint32_t *reg, uint8_t bit, uint8_t mode) {
    if (mode == 0)
        *reg &= ~(1 << bit);
    else
        *reg |= (1 << bit);
}



#define NVIC_ISER0    (*(volatile uint32_t *)0xE000E100U)
#define USART1_IRQn   37




#define BASE_ADDRESS_GPIOA      0x40010800u
#define BASE_ADDRESS_GPIOC      0x40011000u

#define GPIOA_CRL               (*(volatile uint32_t *)(BASE_ADDRESS_GPIOA + 0x00u))
#define GPIOA_CRH               (*(volatile uint32_t *)(BASE_ADDRESS_GPIOA + 0x04u))
#define GPIOA_ODR               (*(volatile uint32_t *)(BASE_ADDRESS_GPIOA + 0x0Cu))

#define GPIOC_CRL               (*(volatile uint32_t *)(BASE_ADDRESS_GPIOC + 0x00u))
#define GPIOC_CRH               (*(volatile uint32_t *)(BASE_ADDRESS_GPIOC + 0x04u))
#define GPIOC_ODR               (*(volatile uint32_t *)(BASE_ADDRESS_GPIOC + 0x0Cu))


#define GPIOx_CRH_MODE_IP           0x00u
#define GPIOx_CRH_MODE_OP_10_MHz    0x01u
#define GPIOx_CRH_MODE_OP_2_MHz     0x02u
#define GPIOx_CRH_MODE_OP_50_MHz    0x03u

#define CNF_IP_ANALOG               0x00u
#define CNF_FLOAT_IP                0x01u
#define CNF_IP_PULLUP_DOWN          0x02u
#define CNF_GP_PUSH_PULL            0x00u
#define CNF_GP_OPEN_DRAIN           0x01u
#define CNF_AF_PUSH_PULL            0x02u
#define CNF_AF_OPEN_DRAIN           0x03u


#define BASE_ADDRESS_RCC            0x40021000u
#define RCC_APB2ENR                 (*(volatile uint32_t *)(BASE_ADDRESS_RCC + 0x18u))

#define IOPAEN                      (1 << 2)
#define IOPCEN                      (1 << 4)
#define USART1EN                    (1 << 14)


typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

#define USART1_BASE     0x40013800u
#define USART1          ((USART_TypeDef *) USART1_BASE)


#define UART_TXE        (1 << 7)
#define UART_TC         (1 << 6)
#define UART_RXNE       (1 << 5)


#define GPIO_PA9_config     ((GPIOx_CRH_MODE_OP_50_MHz << 0) | (CNF_AF_PUSH_PULL << 2))
#define GPIO_PA10_config    ((GPIOx_CRH_MODE_IP << 0) | (CNF_FLOAT_IP << 2))

#endif /* __HW_STM32F103C8T6_H__ */
