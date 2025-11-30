#include "FreeRTOS_Demo.h"

/*引入必须的头文件 */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

/*硬件驱动的头文件*/
#include "LED.h"
#include "Key.h"
#include "usart.h"
#include "LCD.h"
#include "lvgl.h"
#include "lv_port_indev.h"
#include "lv_port_disp.h"

//启动任务的配置
#define START_TASK_TACK		130
#define START_TASK_PRIORITY 1
TaskHandle_t Start_Task_handle;
void Start_Task(void * pvParameters);	

//任务1的配置
#define TASK1_TACK		130
#define TASK1_PRIORITY 2
TaskHandle_t Task1_handle;
void Task1(void * pvParameters);	

//任务2的配置
#define TASK2_TACK		130
#define TASK2_PRIORITY 2
TaskHandle_t Task2_handle;
void Task2(void * pvParameters);	

//任务3的配置
#define LVGL_TACK	1024
#define LVGL_PRIORITY 4
TaskHandle_t LVGL_handle;
void LVGL_Task(void * pvParameters);	


void FreeRTOS_Start(void)
{
	
	//lvgl初始化
	lv_init();
	lv_port_disp_init();
	lv_port_indev_init();
	
	/*1.创建一个启动任务*/
	xTaskCreate( (TaskFunction_t) Start_Task,							//函数地地址
					(char *)"Start_Task", 						//函数地别名，字符串（内容任意）
					(configSTACK_DEPTH_TYPE) START_TASK_TACK,	//任务栈大小，最小130，默认4字节
					(void *)NULL,								//函数地参数（无为NULL）
					(UBaseType_t) START_TASK_PRIORITY,			//任务优先级
					(TaskHandle_t *) &Start_Task_handle);		//任务的句柄地址--类似GPIO_Init(GPIOA,&GPIO_InitStructure)
	/*2.开启任务调度器*/
	vTaskStartScheduler();			//该函数会自动的创建空闲任务
}

//启动父函数-----函数内用于创建全部需要执行的任务(任务1，任务2，任务3)
void Start_Task(void * pvParameters)
{
	printf("Start_Task\r\n");
	/*进入临界区:进入临界区的代码不会被打断*/
	taskENTER_CRITICAL();
	
	/*创建三个任务*/
	xTaskCreate( (TaskFunction_t) Task1,							
					(char *)"Task1", 						
					(configSTACK_DEPTH_TYPE) TASK1_TACK,	
					(void *)NULL,								
					(UBaseType_t) TASK1_PRIORITY,			
					(TaskHandle_t *) &Task1_handle);
				
	xTaskCreate( (TaskFunction_t) Task2,							
					(char *)"Task2", 						
					(configSTACK_DEPTH_TYPE) TASK2_TACK,	
					(void *)NULL,								
					(UBaseType_t) TASK2_PRIORITY,			
					(TaskHandle_t *) &Task2_handle);

	xTaskCreate( (TaskFunction_t) LVGL_Task,							
					(char *)"lvgl_task", 						
					(configSTACK_DEPTH_TYPE) LVGL_TACK,	
					(void *)NULL,								
					(UBaseType_t) LVGL_PRIORITY,			
					(TaskHandle_t *) &LVGL_handle);
				
	/*删除启动任务自己(启动任务只需要将任务启动，之后便不再需要)*/
	vTaskDelete(NULL);
					
	/*退出临界区*/
	taskEXIT_CRITICAL();					
}

//任务1：LED1每500ms闪烁
void Task1(void * pvParameters)
{
	while(1)
	{
		printf("Task2\r\n");
		LED2_Toggle();
		vTaskDelay(500);
	}
}

//任务2：LED2每500ms闪烁
void Task2(void * pvParameters)
{
	while(1)
	{
		printf("Task2\r\n");
		LED1_Toggle();
		vTaskDelay(500);
	}
}


void Switch_CallBack(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	if(code == LV_EVENT_CLICKED)
	{
		printf("开关动作\r\n");
		HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_6);
	}
}

//任务3：按键1按下删除任务1
void LVGL_Task(void * pvParameters)
{	
	//创建ui元素
	lv_obj_t * obj = lv_switch_create(lv_scr_act());
	lv_obj_align(obj,LV_ALIGN_CENTER,0,0);
	lv_obj_set_size(obj,100,50);
	
	lv_obj_t * obj1 = lv_obj_create(lv_scr_act());
	lv_obj_align(obj1,LV_ALIGN_TOP_MID,0,0);
	lv_obj_set_size(obj1,50,50);
	lv_obj_set_style_bg_color(obj1,lv_color_hex(0x00FF00),LV_STATE_PRESSED);
	
	//注册ui控件的回调函数
	lv_obj_add_event_cb(obj,Switch_CallBack,LV_EVENT_CLICKED,NULL); 
	
	
	while(1)
	{	
		lv_timer_handler();
		vTaskDelay(5);
	}
}


