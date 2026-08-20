#include "stdint.h"

#define PERIPH_BASE_ADDR                  (0x40000000UL)
#define GPIOA_OFFSET                      (0x20000UL)
#define GPIOA_BASE_ADDR                   (PERIPH_BASE_ADDR + GPIOA_OFFSET)
#define GPIOA_MODER_OFFSET                (0x00UL)
#define GPIOA_MODER_REG                   (*(volatile uint32_t *)(GPIOA_BASE_ADDR + GPIOA_MODER_OFFSET))
#define RCC_BASE_ADDR                     (0x40023800UL)
#define RCC_AHB1_OFFSET                   (0x30UL)
#define RCC_AHB1_BASE_ADDR                (*(volatile uint32_t *)(RCC_BASE_ADDR + RCC_AHB1_OFFSET))
#define RCC_APB1_OFFSET                   (0x40UL)
#define RCC_APB1_BASE_ADDR                (*(volatile uint32_t *)(RCC_BASE_ADDR + RCC_APB1_OFFSET))
#define UART2_CLK_EN                      (1U << 17U)
#define GPIOA_CLK_EN                      (1U << 0U)
#define ALT_FUNC_OFFSET                   (0x20UL)
#define GPIOA_ALT_FUNC_BASE_ADDR          (*(volatile uint32_t *)(GPIOA_BASE_ADDR + ALT_FUNC_OFFSET))
#define GPIOA_PIN2_AF7_ENABLE             (7U << 8U)
#define GPIOA_PIN3_AF7_ENABLE             (7U << 12U)
#define USART2_BASE_ADDR                  (0x40004400UL)
#define USART_STATUS_REG_OFFSET           (0x00UL)
#define USART_STATUS_REG_BASE_ADDR        (*(volatile uint32_t *)(USART2_BASE_ADDR + USART_STATUS_REG_OFFSET))
#define USART_DATA_REG_OFFSET             (0x04UL)
#define USART_DATA_REG_BASE_ADDR          (*(volatile uint32_t *)(USART2_BASE_ADDR + USART_DATA_REG_OFFSET))
#define USART_BRR_REG_OFFSET              (0x08UL)
#define USART_BRR_BASE_REG_ADDR           (*(volatile uint32_t *)(USART2_BASE_ADDR + USART_BRR_REG_OFFSET))
#define USART_CR1_REG_OFFSET              (0x0CUL)
#define USART_CR1_REG_BASE_ADDR           (*(volatile uint32_t *)(USART2_BASE_ADDR + USART_CR1_REG_OFFSET))
#define UART_EN                           (1U << 13U)
#define USART_BRR                         (0x0683UL)
#define UART_TE                           (1U << 3U)
int main(void)
{
	RCC_AHB1_BASE_ADDR |= GPIOA_CLK_EN;
	RCC_APB1_BASE_ADDR |= UART2_CLK_EN;
	GPIOA_MODER_REG &= ~(1U << 4U);
	GPIOA_MODER_REG |= (1U << 5U);
	GPIOA_MODER_REG &= ~(1U << 6U);
	GPIOA_MODER_REG |= (1U << 7U);
	GPIOA_ALT_FUNC_BASE_ADDR &= ~((0xFU << 8U) | (0xFU << 12U));
	GPIOA_ALT_FUNC_BASE_ADDR |= GPIOA_PIN2_AF7_ENABLE;
	GPIOA_ALT_FUNC_BASE_ADDR |= GPIOA_PIN3_AF7_ENABLE;
	USART_BRR_BASE_REG_ADDR = USART_BRR;
	USART_CR1_REG_BASE_ADDR |= UART_TE;
	USART_CR1_REG_BASE_ADDR |= UART_EN;
	const char buff[8] = "GOYEL\r\n";
	while(1){
		static uint8_t i = 0;
		while(!((USART_STATUS_REG_BASE_ADDR >> 7U) & 1U));
		USART_DATA_REG_BASE_ADDR = buff[i];
		i++;
		if(i>6) i = 0;
		for(uint32_t i = 0; i < 30000; i++);
	}
}
