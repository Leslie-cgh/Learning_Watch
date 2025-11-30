#ifndef __LCD_H_
#define __LCD_H_

#include "gpio.h"
#include "spi.h"

// DMA状态
typedef enum 
{
    DMA_IDLE = 0,
    DMA_BUSY,
    DMA_COMPLETE
} DMA_State_t;

#define LCD_Width 240
#define LCD_High 280

#define Y_OFFSET 20 // 根据屏幕调整

//定义颜色
#define WHITE         	 0xFFFF
#define BLACK         	 0x0000	  
#define BLUE           	 0x001F  
#define BRED             0XF81F
#define GRED 			 0XFFE0
#define GBLUE			 0X07FF
#define RED           	 0xF800
#define MAGENTA       	 0xF81F
#define GREEN         	 0x07E0
#define CYAN          	 0x7FFF
#define YELLOW        	 0xFFE0
#define BROWN 			 0XBC40 //棕色
#define BRRED 			 0XFC07 //棕红色
#define GRAY  			 0X8430 //灰色
#define DARKBLUE      	 0X01CF	//深蓝色
#define LIGHTBLUE      	 0X7D7C	//浅蓝色  
#define GRAYBLUE       	 0X5458 //灰蓝色
#define LIGHTGREEN     	 0X841F //浅绿色F

//定义引脚
#define SCK_PORT    GPIOB                       //SPI的时钟引脚
#define SCK_PIN     GPIO_PIN_3

#define MOSI_PORT   GPIOB                      //SPI的数据发送端
#define MOSI_PIN    GPIO_PIN_5

#define CS_PORT     GPIOB                       //SPI的片选端
#define CS_PIN      GPIO_PIN_6  

#define DC_PORT     GPIOB                       //ST7789V的命令和数据选择端
#define DC_PIN      GPIO_PIN_7

#define RST_PORT    GPIOB                       //LCD复位引脚
#define RST_PIN     GPIO_PIN_8

#define BLK_PORT    GPIOB                       //LCD背光控制引脚
#define BLK_PIN     GPIO_PIN_9

#define LCD_SCLK_Clr() HAL_GPIO_WritePin(SCLK_PORT,SCLK_PIN,GPIO_PIN_RESET)//SCL=SCLK
#define LCD_SCLK_Set() HAL_GPIO_WritePin(SCLK_PORT,SCLK_PIN,GPIO_PIN_SET)

#define LCD_MOSI_Clr() HAL_GPIO_WritePin(MOSI_PORT,MOSI_PIN,GPIO_PIN_RESET)//SDA=MOSI
#define LCD_MOSI_Set() HAL_GPIO_WritePin(MOSI_PORT,MOSI_PIN,GPIO_PIN_SET)

#define LCD_RST_Clr()  HAL_GPIO_WritePin(RST_PORT,RST_PIN,GPIO_PIN_RESET)//RES
#define LCD_RST_Set()  HAL_GPIO_WritePin(RST_PORT,RST_PIN,GPIO_PIN_SET)

#define LCD_DC_Clr()   HAL_GPIO_WritePin(DC_PORT,DC_PIN,GPIO_PIN_RESET)//DC
#define LCD_DC_Set()   HAL_GPIO_WritePin(DC_PORT,DC_PIN,GPIO_PIN_SET)
 		     
#define LCD_CS_Clr()   HAL_GPIO_WritePin(CS_PORT,CS_PIN,GPIO_PIN_RESET)//CS
#define LCD_CS_Set()   HAL_GPIO_WritePin(CS_PORT,CS_PIN,GPIO_PIN_SET)

#define LCD_BLK_Clr()  HAL_GPIO_WritePin(BLK_PORT,BLK_PIN,GPIO_PIN_RESET)//BLK
#define LCD_BLK_Set()  HAL_GPIO_WritePin(BLK_PORT,BLK_PIN,GPIO_PIN_SET)

void LCD_DMA_WriteDataBuffer(uint16_t *data, uint32_t length);
DMA_State_t LCD_DMA_GetState(void);
void LCD_DMA_WaitForComplete(void);
void LCD_FillRect_DMA(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);

void LCD_Init(void);
void LCD_SetWindow(int16_t x0, int16_t y0, int16_t x1, int16_t y1);
void LCD_Fill(uint16_t xsta,uint16_t ysta,uint16_t xend,uint16_t yend,uint16_t color);
void LCD_Clear(uint16_t color);
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color);
void LCD_DrawLine(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint16_t color);
void LCD_DrawRectangle(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint16_t color);
void LCD_DrawCircle(uint16_t x0,uint16_t y0,uint8_t r,uint16_t color);
void LCD_ShowChar(uint16_t x,uint16_t y,uint8_t num,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);
void LCD_ShowString(uint16_t x,uint16_t y,const uint8_t *p,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);
void LCD_ShowIntNum(uint16_t x,uint16_t y,uint16_t num,uint8_t len,uint16_t fc,uint16_t bc,uint8_t sizey);
void LCD_ShowFloatNum(uint16_t x,uint16_t y,float num,uint8_t len,uint16_t fc,uint16_t bc,uint8_t sizey);


#endif
