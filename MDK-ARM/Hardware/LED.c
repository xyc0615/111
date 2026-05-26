#include "LED.h"
#include "gpio.h"
void LED1_ON(void)
{
	HAL_GPIO_WritePin(GPIOA,LED_B_Pin ,GPIO_PIN_RESET);
}

void LED2_ON(void)
{
	HAL_GPIO_WritePin(GPIOA,LED_G_Pin | LED_R_Pin,GPIO_PIN_RESET);
}

void LED1_OFF(void)
{
	HAL_GPIO_WritePin(GPIOA,LED_B_Pin,GPIO_PIN_SET);
}

void LED2_OFF(void)
{
	HAL_GPIO_WritePin(GPIOA,LED_G_Pin | LED_R_Pin,GPIO_PIN_SET);
}
void LED_Toggle(void)
{
	HAL_GPIO_TogglePin(GPIOA,LED_B_Pin | LED_G_Pin | LED_R_Pin);
}

