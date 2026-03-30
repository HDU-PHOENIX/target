/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "app_task.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
osThreadId debugHandle;
osThreadId chassisHandle;
osThreadId motorcontrolHandle;
osThreadId bluetoothHandle;
osThreadId musicHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void debugTask(void const * argument);
void chassisTask(void const * argument);
void motorControlTask(void const * argument);
void bluetoothTask(void const * argument);
void musicTask(void const * argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
  /* place for user code */
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of debug */
  osThreadDef(debug, debugTask, osPriorityNormal, 0, 128);
  debugHandle = osThreadCreate(osThread(debug), NULL);

  /* definition and creation of chassis */
  osThreadDef(chassis, chassisTask, osPriorityRealtime, 0, 512);
  chassisHandle = osThreadCreate(osThread(chassis), NULL);

  /* definition and creation of motorcontrol */
  osThreadDef(motorcontrol, motorControlTask, osPriorityRealtime, 0, 512);
  motorcontrolHandle = osThreadCreate(osThread(motorcontrol), NULL);

  /* definition and creation of bluetooth */
  osThreadDef(bluetooth, bluetoothTask, osPriorityNormal, 0, 512);
  bluetoothHandle = osThreadCreate(osThread(bluetooth), NULL);

  /* definition and creation of music */
  osThreadDef(music, musicTask, osPriorityNormal, 0, 512);
  musicHandle = osThreadCreate(osThread(music), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_debugTask */
/**
  * @brief  Function implementing the debug thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_debugTask */
__weak void debugTask(void const * argument)
{
  /* USER CODE BEGIN debugTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END debugTask */
}

/* USER CODE BEGIN Header_chassisTask */
/**
* @brief Function implementing the chassis thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_chassisTask */
__weak void chassisTask(void const * argument)
{
  /* USER CODE BEGIN chassisTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END chassisTask */
}

/* USER CODE BEGIN Header_motorControlTask */
/**
* @brief Function implementing the motorcontrol thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_motorControlTask */
__weak void motorControlTask(void const * argument)
{
  /* USER CODE BEGIN motorControlTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END motorControlTask */
}

/* USER CODE BEGIN Header_bluetoothTask */
/**
* @brief Function implementing the bluetooth thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_bluetoothTask */
__weak void bluetoothTask(void const * argument)
{
  /* USER CODE BEGIN bluetoothTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END bluetoothTask */
}

/* USER CODE BEGIN Header_musicTask */
/**
* @brief Function implementing the music thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_musicTask */
__weak void musicTask(void const * argument)
{
  /* USER CODE BEGIN musicTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END musicTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */
