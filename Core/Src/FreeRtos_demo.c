#include "FreeRtos_demo.h"
/*FreeRTOS相关的头文件,必须的*/
#include "FreeRTOS.h"
#include "task.h"
/*需要的其他头文件*/
#include "LED.h"
#include "usart.h"
#include "gpio.h"
#include "Key.h"
#include "semphr.h" //信号量相关的头文件
#include <stdio.h>

/*启动任务配置*/
#define START_TASK_STACK 128
#define START_TASK_PRIORITY 1
TaskHandle_t start_task_handle;

void start_task(void * pvParameters);

/*任务1配置*/
#define TASK1_STACK 128
#define TASK1_PRIORITY 2
TaskHandle_t task1_handle;

void task1(void * pvParameters);

/*任务2配置*/
#define TASK2_STACK 128
#define TASK2_PRIORITY 3
TaskHandle_t task2_handle;

void task2(void * pvParameters);
//112233
/*任务3配置*/
#define TASK3_STACK 128
#define TASK3_PRIORITY 4
TaskHandle_t task3_handle;
void task3(void * pvParameters);

QueueHandle_t semphore_handle;

/*启动FreeRTOS*/
void freertos_start(void)
{
	//创建信号量
	// xSemaphoreCreateBinary //x开头的，不会主动释放信号量
	//semphore_handle = xSemaphoreCreateBinary();
	vSemaphoreCreateBinary(semphore_handle); //v开头的，创建完会主动释放一次信号量
    if (semphore_handle != NULL)
    {
        printf("二值信号量创建成功\r\n");
    }

/*1.创建一个启动任务*/
	xTaskCreate((TaskFunction_t) start_task,          		  /* 指向任务函数的指针 */
				(char*)"start_task",          				  /* 任务名字，最大长度(#define configMAX_TASK_NAME_LEN    16) */
				(configSTACK_DEPTH_TYPE) START_TASK_STACK,    /* 任务堆栈大小,单位是4字节 */
				(void *) NULL,        						  /* 传递的任务函数参数 */
				(UBaseType_t) START_TASK_PRIORITY,            /* 任务优先级，范围：0 ~ configMAX_PRIORITIES - 1 */
				(TaskHandle_t *) &start_task_handle);         /* 任务句柄，就是任务的任务控制块 */
    
/*2.启动调度器:会自动创建空闲任务*/
	vTaskStartScheduler();
	
}

/**
* @description: 启动任务:用来创建其他Task
* @param 
* @return {*}
*/
/*3创建其他任务*/
void start_task(void * pvParameters)
{			
		xTaskCreate((TaskFunction_t) task1,          			 /* 指向任务函数的指针 */
					(char*)"task1",          	 				 /* 任务名字，最大长度(#define configMAX_TASK_NAME_LEN    16) */
					(configSTACK_DEPTH_TYPE) TASK1_STACK,        /* 任务堆栈大小,单位是4字节 */
					(void *) NULL,       						 /* 传递的任务函数参数 */
					(UBaseType_t) TASK1_PRIORITY,            	 /* 任务优先级，范围：0 ~ configMAX_PRIORITIES - 1 */
					(TaskHandle_t *) &task1_handle);         	 /* 任务句柄，就是任务的任务控制块 */

		xTaskCreate((TaskFunction_t) task2,          			 /* 指向任务函数的指针 */
					(char*)"task2",          	 				 /* 任务名字，最大长度(#define configMAX_TASK_NAME_LEN    16) */
					(configSTACK_DEPTH_TYPE) TASK2_STACK,        /* 任务堆栈大小,单位是4字节 */
					(void *) NULL,       						 /* 传递的任务函数参数 */
					(UBaseType_t) TASK2_PRIORITY,            	 /* 任务优先级，范围：0 ~ configMAX_PRIORITIES - 1 */
					(TaskHandle_t *) &task2_handle);         	 /* 任务句柄，就是任务的任务控制块 */
		
		xTaskCreate((TaskFunction_t) task3,          			 /* 指向任务函数的指针 */
					(char*)"task3",          	 				 /* 任务名字，最大长度(#define configMAX_TASK_NAME_LEN    16) */
					(configSTACK_DEPTH_TYPE) TASK3_STACK,        /* 任务堆栈大小,单位是4字节 */
					(void *) NULL,       						 /* 传递的任务函数参数 */
					(UBaseType_t) TASK3_PRIORITY,            	 /* 任务优先级，范围：0 ~ configMAX_PRIORITIES - 1 */
					(TaskHandle_t *) &task3_handle);         	 /* 任务句柄，就是任务的任务控制块 */


/*4.删除启动任务自身,启动任务只需要执行一次即可,用完就删*/
		vTaskDelete(NULL);
}

/**
* @description: 任务一:低优先级任务，同高优先级一样的操作，不同的是低优先级任务占用信号量的时间久一点。
 * @param
 * @return { *}
 */
void task1(void * pvParameters)
{
	while(1)
	{
        printf("低优先级Task1获取信号量\r\n");
        xSemaphoreTake(semphore_handle,portMAX_DELAY);
        printf("低优先级Task1正在运行\r\n");
        HAL_Delay(3000);
        printf("低优先级Task1释放信号量\r\n");
        xSemaphoreGive(semphore_handle); 
        vTaskDelay(1000);
	}
}

/**
* @description: 任务二:中等优先级任务，简单的应用任务。
 * @param
 * @return { *}
 */
void task2(void * pvParameters)
{
	while(1)
	{
		printf("中优先级的Task2正在执行\r\n");
        HAL_Delay(1500);
        printf("Task2 执行完成一次.....\r\n");
        vTaskDelay(1000);
	}
}

/**
* @description: 任务三:高优先级任务，会获取二值信号量，获取成功以后打印提示信息，处理完后释放信号量。
 * @param
 * @return { *}
 */
void task3(void * pvParameters)
{
	while(1)
	{
		
        xSemaphoreTake(semphore_handle,portMAX_DELAY);
		printf("高优先级Task3获取信号量\r\n");
        printf("高优先级Task3正在运行\r\n");
        HAL_Delay(1000);
        printf("高优先级Task3释放信号量\r\n");
        xSemaphoreGive(semphore_handle); 
        vTaskDelay(1000);
	}
}

int fputc(int ch, FILE *f)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}
