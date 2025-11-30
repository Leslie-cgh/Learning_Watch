#include "LCD.h"
#include "LCD_Font.h"

// 写命令
void LCD_WriteCmd(uint8_t cmd)
{
    LCD_DC_Clr(); // 发送命令，DC引脚拉低
    LCD_CS_Clr(); // 选中目标
    HAL_SPI_Transmit(&hspi1, &cmd, 1, 100);
    LCD_CS_Set();
}

// 8位写入数据
void LCD_WriteData(uint8_t data)
{
    LCD_DC_Set(); // 发送数据，DC引脚拉高
    LCD_CS_Clr(); // 选中目标
    HAL_SPI_Transmit(&hspi1, &data, 1, 100);
    LCD_CS_Set();
}

// 16位写入数据
void LCD_WriteData16(uint16_t data)
{
    uint8_t Buff[2] = {0};
    Buff[0] = data >> 8;
    Buff[1] = data & 0xFF;
    LCD_DC_Set(); // 发送数据，DC引脚拉高
    LCD_CS_Clr(); // 选中目标
    HAL_SPI_Transmit(&hspi1, Buff, 2, 100);
    LCD_CS_Set();
}

static volatile DMA_State_t dma_state = DMA_IDLE;

// DMA传输完成回调
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if(hspi->Instance == SPI1)
    {
        LCD_CS_Set(); // CS = 1          //取消片选
        dma_state = DMA_COMPLETE;       //DMA状态为完成
    }
}

//LCD使用DMA传输数据
void LCD_DMA_WriteDataBuffer(uint16_t *data, uint32_t length)
{
    if(dma_state == DMA_BUSY) 
	return;
    
	
	
    dma_state = DMA_BUSY;
    
    LCD_DC_Set();   // DC = 1
    LCD_CS_Clr(); // CS = 0
    
    HAL_SPI_Transmit_DMA(&hspi1, (uint8_t*)data, length * 2); // 每个像素2字节
}

DMA_State_t LCD_DMA_GetState(void)
{
    return dma_state;
}

void LCD_DMA_WaitForComplete(void)
{
    while(dma_state == DMA_BUSY)
    {
        // 等待DMA完成
    }
}

// 使用DMA快速填充矩形
void LCD_FillRect_DMA(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    uint32_t width = x2 - x1 + 1;
    uint32_t height = y2 - y1 + 1;
//    uint32_t total_pixels = width * height;
    
    // 设置窗口
    LCD_SetWindow(x1, y1, x2, y2);
    
    // 创建颜色缓冲区（可以优化为静态缓冲区）
    static uint16_t dma_buffer[280]; // 最大一行像素
    uint32_t buffer_size = (width > 280) ? 280 : width;
    
    // 填充缓冲区
    for(uint32_t i = 0; i < buffer_size; i++)
    {
        dma_buffer[i] = (color << 8) | (color >> 8); 			//交换颜色数据
    }
    
    // 分段传输
    for(uint32_t row = 0; row < height; row++)
    {
        LCD_DMA_WriteDataBuffer(dma_buffer, width);
        LCD_DMA_WaitForComplete();
    }
}	

// LCD初始化
void LCD_Init(void)
{
    // 初始化引脚
    HAL_GPIO_WritePin(GPIOB,DC_PIN | RST_PIN | CS_PIN,GPIO_PIN_SET);

    // ST7789V寄存器初始化配置
    LCD_CS_Clr();  // 选中该芯片
    LCD_RST_Clr(); // 复位
    HAL_Delay(100);
    LCD_RST_Set();
    HAL_Delay(100);

    LCD_WriteCmd(0x11); // 退出睡眠
    HAL_Delay(120);

    // 设置显示方向
    LCD_WriteCmd(0x36);
    LCD_WriteData(0x00); // 正常方向

    LCD_BLK_Set(); // 开启背光

    // 设置颜色
    LCD_WriteCmd(0x3A);
    LCD_WriteData(0x55); // RGB565模式

    // 偏移设置 (关键)
    LCD_WriteCmd(0xB0); // RAM控制
    LCD_WriteData(0x00);
    LCD_WriteData(0x00); // X偏移
    LCD_WriteData(0x14); // Y偏移=20 (调整点)

    LCD_WriteCmd(0x33);  // 垂直滚动定义
    LCD_WriteData(0x00); // 顶部固定区域 = 0
    LCD_WriteData(0x00);
    LCD_WriteData(0x01); // 垂直滚动区域 = 280 (0x0118)
    LCD_WriteData(0x40);
    LCD_WriteData(0x00); // 底部固定区域 = 0
    LCD_WriteData(0x14);

    LCD_WriteCmd(0x37); // 设置滚动起始地址
    LCD_WriteData(0x00);
    LCD_WriteData(0x00); // 从0行开始

    // Porch设置
    LCD_WriteCmd(0xB2);
    LCD_WriteData(0x0C);
    LCD_WriteData(0x0C);
    LCD_WriteData(0x00);
    LCD_WriteData(0x33);
    LCD_WriteData(0x33);

    // 门控制
    LCD_WriteCmd(0xB7);
    LCD_WriteData(0x35);

    // 电源配置
    LCD_WriteCmd(0xBB);
    LCD_WriteData(0x19);
    LCD_WriteCmd(0xC0);
    LCD_WriteData(0x2C);
    LCD_WriteCmd(0xC2);
    LCD_WriteData(0x01);
    LCD_WriteCmd(0xC3);
    LCD_WriteData(0x12);
    LCD_WriteCmd(0xC4);
    LCD_WriteData(0x20);

    // MCU接口配置
    LCD_WriteCmd(0xC6);
    LCD_WriteData(0x0F);
    LCD_WriteCmd(0xD0);
    LCD_WriteData(0xA4);
    LCD_WriteData(0xA1);

    // Gamma校正
    LCD_WriteCmd(0xE0);
    LCD_WriteData(0xD0);
    LCD_WriteData(0x04);
    LCD_WriteData(0x0D);
    LCD_WriteData(0x11);
    LCD_WriteData(0x13);
    LCD_WriteData(0x2B);
    LCD_WriteData(0x3F);
    LCD_WriteData(0x54);
    LCD_WriteData(0x4C);
    LCD_WriteData(0x18);
    LCD_WriteData(0x0D);
    LCD_WriteData(0x0B);
    LCD_WriteData(0x1F);
    LCD_WriteData(0x23);

    LCD_WriteCmd(0xE1);
    LCD_WriteData(0xD0);
    LCD_WriteData(0x04);
    LCD_WriteData(0x0C);
    LCD_WriteData(0x11);
    LCD_WriteData(0x13);
    LCD_WriteData(0x2C);
    LCD_WriteData(0x3F);
    LCD_WriteData(0x44);
    LCD_WriteData(0x51);
    LCD_WriteData(0x2F);
    LCD_WriteData(0x1F);
    LCD_WriteData(0x1F);
    LCD_WriteData(0x20);
    LCD_WriteData(0x23);

    LCD_WriteCmd(0x21); // 关闭反显

    LCD_WriteCmd(0x29); // 开启显示
    HAL_Delay(100);

    LCD_Clear(0xFFFF);
}

//LCD设置窗口大小
void LCD_SetWindow(int16_t x0, int16_t y0, int16_t x1, int16_t y1)
{
    // 应用Y轴偏移
    y0 += Y_OFFSET;
    y1 += Y_OFFSET;

    LCD_WriteCmd(0x2A); // 列地址设置
    LCD_WriteData(x0 >> 8);
    LCD_WriteData(x0 & 0xFF);
    LCD_WriteData(x1 >> 8);
    LCD_WriteData(x1 & 0xFF);

    LCD_WriteCmd(0x2B); // 行地址设置
    LCD_WriteData(y0 >> 8);
    LCD_WriteData(y0 & 0xFF);
    LCD_WriteData(y1 >> 8);
    LCD_WriteData(y1 & 0xFF);

    LCD_WriteCmd(0x2C); // 开始写入GRAM
}

//LCD填充函数
void LCD_Fill(uint16_t xsta,uint16_t ysta,uint16_t xend,uint16_t yend,uint16_t color)
{          	
// 确保坐标在有效范围内
    if(xend > LCD_Width) xend = LCD_Width;
    if(yend > LCD_High) yend = LCD_High;
    if(xsta >= xend || ysta >= yend) return;
    
    // 设置显示范围
    LCD_SetWindow(xsta, ysta + Y_OFFSET, xend - 1, yend - 1 + Y_OFFSET);
    
    // 计算需要填充的像素数量
    uint32_t pixel_count = (xend - xsta) * (yend - ysta);
    
    // 填充所有像素
    for(uint32_t i = 0; i < pixel_count; i++)
    {
        LCD_WriteData16(color);
    }	
}

//LCD清屏函数
void LCD_Clear(uint16_t color)
{
    // 清除整个驱动区域 (240x320)
    LCD_SetWindow(0, -Y_OFFSET, 239, 279 - Y_OFFSET);

    uint32_t total_pixels = 240 * 280;
    for (uint32_t i = 0; i < total_pixels; i++)
    {
        LCD_WriteData16(color);
    }
}

//LCD画点函数
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color)
{
    if (x >= LCD_Width || y >= LCD_High)
    {
        return;
    }
    LCD_SetWindow(x, y, x+20, y+20);
    LCD_WriteData16(color);
}

//LCD画线函数
void LCD_DrawLine(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint16_t color)
{
	uint16_t t; 
	int xerr=0,yerr=0,delta_x,delta_y,distance;
	int incx,incy,uRow,uCol;
	delta_x=x2-x1; //计算坐标增量 
	delta_y=y2-y1;
	uRow=x1;//画线起点坐标
	uCol=y1;
	if(delta_x>0)incx=1; //设置单步方向 
	else if (delta_x==0)incx=0;//垂直线 
	else {incx=-1;delta_x=-delta_x;}
	if(delta_y>0)incy=1;
	else if (delta_y==0)incy=0;//水平线 
	else {incy=-1;delta_y=-delta_y;}
	if(delta_x>delta_y)distance=delta_x; //选取基本增量坐标轴 
	else distance=delta_y;
	for(t=0;t<distance+1;t++)
	{
		LCD_DrawPoint(uRow,uCol,color);//画点
		xerr+=delta_x;
		yerr+=delta_y;
		if(xerr>distance)
		{
			xerr-=distance;
			uRow+=incx;
		}
		if(yerr>distance)
		{
			yerr-=distance;
			uCol+=incy;
		}
	}
}

//LCD画框函数
void LCD_DrawRectangle(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint16_t color)
{
	LCD_DrawLine(x1,y1,x1,y2,color);
	LCD_DrawLine(x1,y1,x2,y1,color);
	LCD_DrawLine(x1,y2,x2,y2,color);
	LCD_DrawLine(x2,y1,x2,y2,color);
}

//LCD画圆函数
void LCD_DrawCircle(uint16_t x0,uint16_t y0,uint8_t r,uint16_t color)
{
	int a,b;
	a=0;b=r;	  
	while(a<=b)
	{
		LCD_DrawPoint(x0-b,y0-a,color);             //3           
		LCD_DrawPoint(x0+b,y0-a,color);             //0           
		LCD_DrawPoint(x0-a,y0+b,color);             //1                
		LCD_DrawPoint(x0-a,y0-b,color);             //2             
		LCD_DrawPoint(x0+b,y0+a,color);             //4               
		LCD_DrawPoint(x0+a,y0-b,color);             //5
		LCD_DrawPoint(x0+a,y0+b,color);             //6 
		LCD_DrawPoint(x0-b,y0+a,color);             //7
		a++;
		if((a*a+b*b)>(r*r))//判断要画的点是否过远
		{
			b--;
		}
	}
}

//LCD显示字符函数
void LCD_ShowChar(uint16_t x,uint16_t y,uint8_t num,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode)
{
	uint8_t temp,sizex,t,m=0;
	uint16_t i,TypefaceNum;//一个字符所占字节大小
	uint16_t x0=x;
	sizex=sizey/2;
	TypefaceNum=(sizex/8+((sizex%8)?1:0))*sizey;
	num=num-' ';    //得到偏移后的值
	LCD_SetWindow(x,y,x+sizex-1,y+sizey-1);  //设置光标位置 
	for(i=0;i<TypefaceNum;i++)
	{ 
		if(sizey==12)temp=ascii_1206[num][i];		       //调用6x12字体
		else if(sizey==16)temp=ascii_1608[num][i];		 //调用8x16字体
		else if(sizey==24)temp=ascii_2412[num][i];		 //调用12x24字体
		else if(sizey==32)temp=ascii_3216[num][i];		 //调用16x32字体
		else return;
		for(t=0;t<8;t++)
		{
			if(!mode)//非叠加模式
			{
				if(temp&(0x01<<t))LCD_WriteData16(fc);
				else LCD_WriteData16(bc);
				m++;
				if(m%sizex==0)
				{
					m=0;
					break;
				}
			}
			else//叠加模式
			{
				if(temp&(0x01<<t))LCD_DrawPoint(x,y,fc);//画一个点
				x++;
				if((x-x0)==sizex)
				{
					x=x0;
					y++;
					break;
				}
			}
		}
	}   	 	  
}

//LCD显示字符串
void LCD_ShowString(uint16_t x,uint16_t y,const uint8_t *p,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode)
{         
	while(*p!='\0')
	{       
		LCD_ShowChar(x,y,*p,fc,bc,sizey,mode);
		x+=sizey/2;
		p++;
	}  
}

//幂运算
uint32_t mypow(uint8_t m,uint8_t n)
{
	uint32_t result=1;	 
	while(n--)result*=m;
	return result;
}

//LCD显示整数
void LCD_ShowIntNum(uint16_t x,uint16_t y,uint16_t num,uint8_t len,uint16_t fc,uint16_t bc,uint8_t sizey)
{         	
	uint8_t t,temp;
	uint8_t enshow=0;
	uint8_t sizex=sizey/2;
	for(t=0;t<len;t++)
	{
		temp=(num/mypow(10,len-t-1))%10;
		if(enshow==0&&t<(len-1))
		{
			if(temp==0)
			{
				LCD_ShowChar(x+t*sizex,y,' ',fc,bc,sizey,0);
				continue;
			}else enshow=1; 
		 	 
		}
	 	LCD_ShowChar(x+t*sizex,y,temp+48,fc,bc,sizey,0);
	}
} 

//LCD显示浮点数
void LCD_ShowFloatNum(uint16_t x,uint16_t y,float num,uint8_t len,uint16_t fc,uint16_t bc,uint8_t sizey)
{         	
	uint8_t t,temp,sizex;
	uint16_t num1;
	sizex=sizey/2;
	num1=num*100;
	for(t=0;t<len;t++)
	{
		temp=(num1/mypow(10,len-t-1))%10;
		if(t==(len-2))
		{
			LCD_ShowChar(x+(len-2)*sizex,y,'.',fc,bc,sizey,0);
			t++;
			len+=1;
		}
	 	LCD_ShowChar(x+t*sizex,y,temp+48,fc,bc,sizey,0);
	}
}

