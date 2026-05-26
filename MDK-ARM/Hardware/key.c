#include "LED.h"
#include "gpio.h"
uint8_t KeyNum = 0;
uint8_t KeyNum_Init(void)
{
	KeyNum = 0;
	if((HAL_GPIO_ReadPin(GPIOB, Key1_Pin) == GPIO_PIN_RESET))
    {
		KeyNum = 1;
		HAL_Delay(20);
		while(HAL_GPIO_ReadPin(GPIOB,Key1_Pin) == GPIO_PIN_SET);
		HAL_Delay(20);
    }
	if((HAL_GPIO_ReadPin(GPIOB, Key2_Pin) == GPIO_PIN_RESET))
    {
		KeyNum = 2;
		HAL_Delay(20);
		while(HAL_GPIO_ReadPin(GPIOB,Key2_Pin) == GPIO_PIN_SET);
		HAL_Delay(20);
    }
	return KeyNum;
}
