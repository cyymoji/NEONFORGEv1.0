/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include<string.h>
#include <math.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define base_speed 60
#define step_speed 50
#define MAX_WHEEL_SPEED 25.0f
#define BIG_ARM_MAX 800    
#define BIG_ARM_MIN 0       
#define SMALL_ARM_MAX 800 
#define SMALL_ARM_MIN 0
#define ARM_STEP 30 



/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t arr; 
uint32_t last_move_tick = 0; 
uint32_t last=0;
uint32_t last_print_time = 0; 
typedef struct 
{
    float kp, ki, kd;
    float integral;
    float last_error;
    int32_t target_pos;    
    int32_t actual_pos;    
    int16_t pwm_out;       
} Pos_PID_t;
typedef struct 
{
    float kp, ki, kd;
    float integral;
    float last_error;
    float target_speed;
    float actual_speed;
    int16_t last_encoder;
    int16_t pwm_out;
} PID_t;
PID_t motor_pid[4] = 
{
    {10.0f, 0.8f, 0.0f, 0, 0, 0, 0, 0, 0}, // LF
    {10.0f, 0.8f, 0.0f, 0, 0, 0, 0, 0, 0}, // RF
    {10.0f, 0.8f, 0.0f, 0, 0, 0, 0, 0, 0}, // LB
    {10.0f, 0.8f, 0.0f, 0, 0, 0, 0, 0, 0},  // RB
};
Pos_PID_t arm_pid[1] = 
{
  {3.0f, 1.0f, 1.0f, 0, 0, 0, 0, 0, 0},//SMALL

};

volatile int32_t enc_lf= 0;  
volatile int32_t enc_rf = 0; 
volatile int32_t small_arm_actual_pos = 0; 
volatile int16_t small_arm_last_cnt = 0; 
static float current_pwm = 0.0f;   
/* USER CODE BEGIN PV */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void car_control(char cmd);
void car_set(uint8_t id, int16_t pwm);
void arm_set(uint8_t id, int16_t pwm);
void car_control(char cmd);
int32_t Get_Encoder(uint8_t id);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_TIM1_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM5_Init();
  MX_TIM11_Init();
  MX_TIM12_Init();
  MX_TIM14_Init();
  MX_USART3_UART_Init();
  MX_TIM6_Init();
  /* USER CODE BEGIN 2 */
  HAL_UART_Receive_IT(&huart3, &arr, 1);
  HAL_TIM_PWM_Start(&htim11,TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim14,TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim12,TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_4);
  HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_3);
   __HAL_TIM_SET_COMPARE(&htim14, TIM_CHANNEL_1, 0);
  __HAL_TIM_SET_COMPARE(&htim11, TIM_CHANNEL_1, 0);
  __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_2, 0);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 0);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 0);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 0);
  HAL_GPIO_WritePin(BIG_DIR_GPIO_Port, BIG_DIR_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SMALL_DIR_GPIO_Port, SMALL_DIR_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LF_DIR_GPIO_Port, LF_DIR_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(RF_DIR_GPIO_Port, RF_DIR_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LB_DIR_GPIO_Port, LB_DIR_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(RB_DIR_GPIO_Port, RB_DIR_Pin, GPIO_PIN_RESET);
  car_control('X');
  car_set(0, 0); car_set(1, 0); car_set(2, 0); car_set(3, 0);
  arm_set(0, 0); arm_set(1, 0);
  HAL_TIM_Base_Start_IT(&htim6);
  HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL); 
  HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL); 
  HAL_TIM_Encoder_Start(&htim5, TIM_CHANNEL_ALL); 
  for(int i = 0; i < 4; i++) 
  {
    motor_pid[i].last_encoder = Get_Encoder(i);
  }
  arm_pid[0].integral = 0;
  arm_pid[0].last_error = 0;
  arm_pid[0].actual_pos = Get_Encoder(4);
  arm_pid[0].target_pos = arm_pid[0].actual_pos;
  small_arm_last_cnt = (int16_t)__HAL_TIM_GET_COUNTER(&htim5);
  small_arm_actual_pos = 0; 
  arm_pid[0].actual_pos = 0;
  arm_pid[0].target_pos = 0; 
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    // uint8_t last_print_tick = 0;
    // if (HAL_GetTick() - last_print_tick >= 100) 
    // {
    // last_print_tick = HAL_GetTick();
    // char tx_buf[32];
    

    // int len = sprintf(tx_buf, "%d,%d,%d,%d\n", motor_pid[0].actual_speed, motor_pid[1].actual_speed, motor_pid[2].actual_speed, motor_pid[3].actual_speed);
    // int len = sprintf(tx_buf, "%d,%d,%d,%d\n", Get_Encoder(0), Get_Encoder(1), Get_Encoder(2), Get_Encoder(3));
    
    // HAL_UART_Transmit(&huart3, (uint8_t*)tx_buf, len, 10);
    // }
    // car_control('W');
    // HAL_Delay(1000);
    // car_control('S');
    // HAL_Delay(1000);
    // car_control('A');
    // HAL_Delay(1000);
    // car_control('D');
    // HAL_Delay(1000);
    // car_control('Q');
    // HAL_Delay(1000);
    // car_control('E');
    // HAL_Delay(1000);
    // car_control('X');
    // HAL_Delay(1000);
    //  char tx_buf[128]; 
      
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if(huart->Instance==USART3)
  {
    __HAL_UART_CLEAR_OREFLAG(huart);
    if (arr == 'W' || arr == 'A' || arr == 'S' || arr == 'D' || arr == 'Q'|| arr == 'J' || arr == 'K'  || arr == 'U' || arr == 'I' || arr == 'E'  || arr == 'R'|| arr == 'X' ) 
    {
      car_control(arr);
      last=HAL_GetTick();
         
    }
    HAL_UART_Transmit(&huart3, &arr, 1, 100); // 回显收到的字符
    HAL_UART_Receive_IT(&huart3,&arr,1);
  }
}

void arm_set(uint8_t id, int16_t pwm)
{
    GPIO_TypeDef *dir_port;
    uint16_t dir_pin;
    TIM_HandleTypeDef *htim;
    uint32_t channel;
    switch(id)
    {
        case 0: dir_port = BIG_DIR_GPIO_Port; dir_pin = BIG_DIR_Pin; htim = &htim11; channel = TIM_CHANNEL_1; break;
        case 1: dir_port =SMALL_DIR_GPIO_Port; dir_pin =  SMALL_DIR_Pin; htim = &htim14; channel = TIM_CHANNEL_1; break;
        default: return;
    }
    if(id==1)
    {
        if (pwm > 0 && pwm < 200) pwm = 200; 
        if (pwm < 0 && pwm > -200) pwm = -200;
    }
    if (pwm > 0) 
    {
        HAL_GPIO_WritePin(dir_port, dir_pin, GPIO_PIN_SET);
        __HAL_TIM_SET_COMPARE(htim, channel, pwm);
    } 
    if (pwm < 0) 
    {
        HAL_GPIO_WritePin(dir_port, dir_pin, GPIO_PIN_RESET);
        pwm = -pwm;
        __HAL_TIM_SET_COMPARE(htim, channel, pwm);
        
    } 
    if(pwm==0)
    { 
        __HAL_TIM_SET_COMPARE(htim, channel, 0); 
        HAL_GPIO_WritePin(dir_port, dir_pin, GPIO_PIN_RESET); 
    }
}

void car_set(uint8_t id, int16_t pwm)
{
    GPIO_TypeDef *dir_port;
    uint16_t dir_pin;
    TIM_HandleTypeDef *htim;
    uint32_t channel;

    switch(id)
    {
        case 0: dir_port = LF_DIR_GPIO_Port; dir_pin = LF_DIR_Pin; htim = &htim12; channel = TIM_CHANNEL_2; break;
        case 1: dir_port = RF_DIR_GPIO_Port; dir_pin = RF_DIR_Pin; htim = &htim1; channel = TIM_CHANNEL_4; break;
        case 2: dir_port = LB_DIR_GPIO_Port; dir_pin = LB_DIR_Pin; htim = &htim1; channel = TIM_CHANNEL_2; break;
        case 3: dir_port = RB_DIR_GPIO_Port; dir_pin = RB_DIR_Pin; htim = &htim1; channel = TIM_CHANNEL_3; break;
        default: return;
    }
    // if (pwm > 0 && pwm < 200) pwm = 0; 
    // if (pwm < 0 && pwm > -550) pwm = -550;
    // if (pwm > 0 && pwm < 550) pwm = 550; 
    // if (pwm > 0) 
    // {
    //     if (id == 1 || id == 3) pwm += 200;
    // } else if (pwm < 0) 
    // {
    //     if (id == 0 || id == 2) pwm -= 200; 
    // }
    if (pwm > 0) 
    {
        if(id==3||id==1)
        {
           HAL_GPIO_WritePin(dir_port, dir_pin, GPIO_PIN_RESET);
        }
        else
        {
           HAL_GPIO_WritePin(dir_port, dir_pin, GPIO_PIN_SET);
           //pwm=pwm*BUCHANG;
        }
        __HAL_TIM_SET_COMPARE(htim, channel, pwm);
    } 
    if (pwm < 0) 
    {
       if(id==1||id==3)
        {
           HAL_GPIO_WritePin(dir_port, dir_pin, GPIO_PIN_SET);
           //pwm=pwm*BUCHANG;
        }
        else
        {
           HAL_GPIO_WritePin(dir_port, dir_pin, GPIO_PIN_RESET);
        }
        pwm = -pwm;
        __HAL_TIM_SET_COMPARE(htim, channel, pwm);
        
    } 
    if(pwm==0)
    { 
        __HAL_TIM_SET_COMPARE(htim, channel, 0); 
        HAL_GPIO_WritePin(dir_port, dir_pin, GPIO_PIN_RESET);
    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_7) 
    {
        if ((GPIOE->IDR & GPIO_PIN_9) != 0) 
            enc_lf++;
        else 
            enc_lf--;
    }
    if (GPIO_Pin == GPIO_PIN_10) 
    {
        if ((GPIOC->IDR & GPIO_PIN_12) != 0) 
            enc_rf++;
        else 
            enc_rf--;
    }
}

int32_t Get_Encoder(uint8_t id) 
{
    if (id == 0) 
        return (int32_t)__HAL_TIM_GET_COUNTER(&htim4);
    if (id == 1) 
        return (int32_t)__HAL_TIM_GET_COUNTER(&htim3); 
    if (id == 2) 
        return ((int32_t)enc_lf)*2;                        
    if (id == 3) 
        return -((int32_t)enc_rf*2);
    if (id == 4) 
        return small_arm_actual_pos;                  
    return 0;
}
// static float current_ramp_target[4] = {0.0f, 0.0f, 0.0f, 0.0f};
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6)
    {
        if (HAL_GetTick() - last > 1500) 
        {
           car_control('X');
           last=0; 
        }
           int16_t current_cnt = (int16_t)__HAL_TIM_GET_COUNTER(&htim5);
           int16_t delta = current_cnt - small_arm_last_cnt;
           small_arm_last_cnt = current_cnt;
           small_arm_actual_pos += delta;
           arm_pid[0].actual_pos = Get_Encoder(4); // 小臂

            float error = (float)(arm_pid[0].target_pos - arm_pid[0].actual_pos);

            if (error > -10 && error < 10)
            {
                error = 0;
                arm_pid[0].integral = 0; 

            } 

            arm_pid[0].integral += error;
            if (arm_pid[0].integral > 200) arm_pid[0].integral = 200;
            if (arm_pid[0].integral < -200) arm_pid[0].integral = -200;

            float derivative = error - arm_pid[0].last_error;
            arm_pid[0].last_error = error;

         
            float output = (arm_pid[0].kp * error) + 
                           (arm_pid[0].ki * arm_pid[0].integral) + 
                           (arm_pid[0].kd * derivative);

         
            if (output > 625) output = 625;
            if (output < -625) output = -625;
            arm_pid[0].pwm_out = (int32_t)output;

            arm_set(1, arm_pid[0].pwm_out);
            // char dbg[64];
            // int len = sprintf(dbg, "Tgt:%d, Act:%d, Err:%.1f, PWM:%d\r\n", 
            // arm_pid[0].target_pos, arm_pid[0].actual_pos, error, arm_pid[0].pwm_out);
            // HAL_UART_Transmit(&huart3, (uint8_t*)dbg, len, 100);

    
    //     for (int i = 0; i < 4; i++)
    //     {
             
        
    //         int32_t current_enc = Get_Encoder(i);
            
            
    //         int32_t delta = current_enc - motor_pid[i].last_encoder;
    //         motor_pid[i].last_encoder = current_enc;
    //         motor_pid[i].actual_speed = (float)delta; 


    //         if (motor_pid[i].target_speed == 0) 
    //         {
    //             current_ramp_target[i] = 0;
    //         } else if (motor_pid[i].target_speed > current_ramp_target[i]) 
    //         {
    //             current_ramp_target[i] += 0.4f; 
    //             if (current_ramp_target[i] > motor_pid[i].target_speed) 
    //                 current_ramp_target[i] = motor_pid[i].target_speed;
    //         } 
    //         else if (motor_pid[i].target_speed < current_ramp_target[i]) 
    //         {
    //             current_ramp_target[i] -= 2.0f;
    //             if (current_ramp_target[i] < motor_pid[i].target_speed) 
    //                 current_ramp_target[i] = motor_pid[i].target_speed;
    //         }

            
    //         float error = current_ramp_target[i] - motor_pid[i].actual_speed;
            
            
    //         motor_pid[i].integral += error;
    //         if (motor_pid[i].integral > 100) motor_pid[i].integral =100;
    //         if (motor_pid[i].integral < -100) motor_pid[i].integral = -100;

            
    //         float derivative = error - motor_pid[i].last_error;
    //         motor_pid[i].last_error = error;


            
    //         float current_kp = motor_pid[i].kp;
        
    //         if (motor_pid[i].target_speed > 0) 
    //         {
          
    //             if (i == 1 || i == 3) current_kp = motor_pid[i].kp * 2.0f;
    //         } 
    //         else if (motor_pid[i].target_speed < 0) 
    //         {
           
    //             if (i == 0 || i == 2) current_kp = motor_pid[i].kp * 2.0f;
    //         }

        
           
    //         float output = (current_kp * error) + 
    //                        (motor_pid[i].ki * motor_pid[i].integral) + 
    //                        (motor_pid[i].kd * derivative);

            
    //         if (output > 600) output = 600;
    //         if (output < -600) output = -600;

        
    //         if (motor_pid[i].target_speed == 0) 
    //         {
            
        
    //            if (output < -300) output = -300; 
    //            if (motor_pid[i].actual_speed < 50 && motor_pid[i].actual_speed > -50) 
    //            {
    //             output = 0; 
    //             motor_pid[i].integral = 0; 
    //            }
    //         }

    //         motor_pid[i].pwm_out = (int32_t)output;

            
    //         car_set(i, motor_pid[i].pwm_out);
    //         // char dbg[64];
    //         // int len = sprintf(dbg, "%d,Tgt:%d, Act:%d, Err:%.1f, PWM:%d\r\n", i,
    //         // motor_pid[0].target_speed, motor_pid[0].actual_speed, error, motor_pid[0].pwm_out);
    //         // HAL_UART_Transmit(&huart3, (uint8_t*)dbg, len, 100);
    //     }
    }
}





// void car_control(char cmd)
// {
    
//     float target =50.0f; 
//     float BUCHANG = 1.45f;
//     switch(cmd)
//     {
//         case 'S': case 's': // 前进
//             motor_pid[0].target_speed =target*BUCHANG;
//             motor_pid[1].target_speed =target;
//             motor_pid[2].target_speed =target;
//             motor_pid[3].target_speed =target*BUCHANG;
//             break;
//         case 'W': case 'w': // 后退
//             motor_pid[0].target_speed = -target;
//             motor_pid[1].target_speed = -target*BUCHANG;
//             motor_pid[2].target_speed = -target;
//             motor_pid[3].target_speed = -target*BUCHANG;
//             break;
//         case 'D': case 'd': // 左移
//             motor_pid[0].target_speed = -target; 
//             motor_pid[1].target_speed = target;  
//             motor_pid[2].target_speed =target;  
//             motor_pid[3].target_speed = -target; 
//             break;
//         case 'A': case 'a': // 右移
//             motor_pid[0].target_speed =target*BUCHANG;  
//             motor_pid[1].target_speed = -target*BUCHANG; 
//             motor_pid[2].target_speed = -target*BUCHANG; 
//             motor_pid[3].target_speed = target*BUCHANG;  
//             break;
//         case 'Q': case 'q': // 原地左转
//             motor_pid[0].target_speed = -target; 
//             motor_pid[1].target_speed = target;  
//             motor_pid[2].target_speed = -target*BUCHANG;  
//             motor_pid[3].target_speed = target*BUCHANG; 
//             break;
//         case 'E': case 'e': // 原地右转
//             motor_pid[0].target_speed = target*BUCHANG; 
//             motor_pid[1].target_speed = -target*BUCHANG;  
//             motor_pid[2].target_speed = target;  
//             motor_pid[3].target_speed = -target; 
//             break;
//        case 'U': case 'u':
//            arm_set(0,200);
//             break;
//         case 'I': case 'i':
//             arm_set(0,-280);
//             break;
//         case 'J': case 'j':
//             arm_pid[0].target_pos += 50;
//             if(arm_pid[0].target_pos >= 500) 
//             {
//                 arm_pid[0].target_pos = 500; 
//             }
//             break;
//         case 'K': case 'k':
//             //arm_set(1, 700);
//             arm_pid[0].target_pos -= 50;
//             if(arm_pid[0].target_pos <= -300) 
//             {
//                 arm_pid[0].target_pos = -300; 
//             }
//             break;
//         case 'X': case 'x': // 停止
//             car_set(0, 0);
//             car_set(1, 0);
//             car_set(2, 0);
//             car_set(3, 0);
//             arm_set(0, 0);
//             arm_set(1, 0);
//             for(int i = 0; i < 4; i++) 
//             {
//                motor_pid[i].target_speed = 0; 
//                motor_pid[i].integral = 0;     
//                motor_pid[i].last_error = 0;
//             }
//                __HAL_TIM_SET_COMPARE(&htim14, TIM_CHANNEL_1, 0);
//                __HAL_TIM_SET_COMPARE(&htim11, TIM_CHANNEL_1, 0);
//                __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_2, 0);
//                __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 0);
//                __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 0);
//                __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 0);
//             break;
//         default:
//             car_set(0, 0);
//             car_set(1, 0);
//             car_set(2, 0);
//             car_set(3, 0);
//             arm_set(0, 0);
//             arm_set(1, 0);
//             for(int i = 0; i < 4; i++) 
//             {
//                motor_pid[i].target_speed = 0; 
//                motor_pid[i].integral = 0;     
//                motor_pid[i].last_error = 0;
//             }
//                __HAL_TIM_SET_COMPARE(&htim14, TIM_CHANNEL_1, 0);
//                __HAL_TIM_SET_COMPARE(&htim11, TIM_CHANNEL_1, 0);
//                __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_2, 0);
//                __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 0);
//                __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 0);
//                __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 0);
//             break;
//     }
// }




void car_control(char cmd)
{
    switch(cmd)
    {
        case 'S': case 's': // 前进
            car_set(0, 500); // 左前
            car_set(1, 500); // 右前
            car_set(2, 500); // 左后
            car_set(3, 500); // 右后
            break;
        case 'W': case 'w': // 后退
           car_set(0, -500); // 左前
           car_set(1, -500); // 右前
           car_set(2, -500); // 左后
           car_set(3, -500); // 右后
            break;
        case 'D': case 'd': // 左移
           car_set(0, -500); // 左前
           car_set(1, 500); // 右前
           car_set(2, 500); // 左后
           car_set(3, -500); // 右后
            break;
        case 'A': case 'a': // 右移
           car_set(0, 500); // 左前
           car_set(1, -500); // 右前
           car_set(2, -500); // 左后
           car_set(3, 500); // 右后
            break;
        case 'Q': case 'q': // 原地左转
            car_set(0, -450); // 左前
            car_set(1, 450); // 右前
            car_set(2, -450); // 左后
            car_set(3, 450); // 右后 
            break;
        case 'E': case 'e': // 原地右转
            car_set(0, 700); // 左前
            car_set(1, -700); // 右前
            car_set(2, 700); // 左后
            car_set(3, -700); // 右后 
            break;
        case 'X': case 'x': // 停止
            car_set(0, 0);
            car_set(1, 0);
            car_set(2, 0);
            car_set(3, 0);
            arm_set(0, 0);
            arm_set(1, 0);
            __HAL_TIM_SET_COMPARE(&htim14, TIM_CHANNEL_1, 0);
            __HAL_TIM_SET_COMPARE(&htim11, TIM_CHANNEL_1, 0);
            __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_2, 0);
            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 0);
            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 0);
            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 0);
            break;
        case 'U': case 'u':
           arm_set(0,200);
            break;
        case 'I': case 'i':
            arm_set(0,-280);
            break;
        case 'J': case 'j':
            //arm_set(1, -700);
            arm_pid[0].target_pos += 50;
            if(arm_pid[0].target_pos >= 500) 
            {
                arm_pid[0].target_pos = 500; 
            }
            break;
        case 'K': case 'k':
            //arm_set(1, 700);
            arm_pid[0].target_pos -= 50;
            if(arm_pid[0].target_pos < -460) 
            {
                arm_pid[0].target_pos = -460; 
            }
            break;
        default:
            car_set(0, 0);
            car_set(1, 0);
            car_set(2, 0);
            car_set(3, 0);
            arm_set(0, 0);
            arm_set(1, 0);
            __HAL_TIM_SET_COMPARE(&htim14, TIM_CHANNEL_1, 0);
            __HAL_TIM_SET_COMPARE(&htim11, TIM_CHANNEL_1, 0);
            __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_2, 0);
            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 0);
            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 0);
            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 0);
            break;
    }
}


/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
