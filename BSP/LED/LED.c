#include "stm32f4xx.h"                  // Device header

void LED1_ON(void)
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_RESET);
}

void LED2_ON(void)
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,GPIO_PIN_RESET);
}

void LED1_OFF(void)
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_SET);
	
}

void LED2_OFF(void)
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,GPIO_PIN_SET);
}

void LED1_Toggle(void)
{
	HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_6);
}

void LED2_Toggle(void)
{
	HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_7);
}
