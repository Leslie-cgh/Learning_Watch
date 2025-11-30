#include "stm32f4xx.h"                  // Device header
#include "Key.h"

uint8_t Key_GetNum(void)
{
	uint8_t KeyNum = 0;
	if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_3) == 0)
	{
		HAL_Delay(10);
		KeyNum = 1;
	}
	if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_4) == 0)
	{
		HAL_Delay(10);
		KeyNum = 2;
	}
	return KeyNum;
}
