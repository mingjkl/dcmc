/*
 * @Author: emmovo
 * @Date: 2023-07-19 02:37:50
 * @LastEditors: emmovo
 * @LastEditTime: 2023-07-28 08:50:25
 * @FilePath: \firmware\Core\Src\action.c
 * @Description: 
 * 
 * Copyright (c) 2023 by mingjkl@live.com/emmovo.com, All Rights Reserved. 
 */

#include "action.h"
#include "main.h"
#include "log.h"
#include "ctrl_logic.h"

#define MOTOR_BRAKE_TIME_MS 200     // motor brake time, unit: ms

#define IO_LEVEL_FILT_WAIT_TIME_MS 1    // io level filter wait time, unit: ms
#define IO_LEVEL_FILT_TIMES 5           // io level filter times
#define IO_DEFAULT_LEVEL GPIO_PIN_SET   // io default level


#define ADC1_FILTER_TIMES 20      // vin and set current threshold adc filter times
#define ADC2_FILTER_TIMES 200     // motor current adc filter times

#define CUR_SAMPLE_DELAY_TIME 1     // motor current sample delay time


struct status_data_s status_data;
struct status_data_s status_data_last;

uint16_t cur_sample_delay_cnt = 0;

void cur_sample_delay_set(uint16_t cnt)
{
  cur_sample_delay_cnt = cnt;
}

uint16_t cur_sample_delay_get(void)
{
  return cur_sample_delay_cnt;
}

void cur_sample_delay_dec(void)
{
  if(cur_sample_delay_cnt > 0)
  {
    cur_sample_delay_cnt--;
  }
}

/**
 * @brief this function will init status_data and status_data_last
 * 
 */

void status_init(void)
{
    status_data.key1_state = get_key1_state();
    status_data.key2_state = get_key2_state();
    status_data.key3_state = get_key3_state();
    status_data.key4_state = get_key4_state();

    status_data.contact1_state = get_contact1_state();
    status_data.contact2_state = get_contact2_state();
    status_data.contact3_state = get_contact3_state();

    status_data.motor1_cur = 0;
    status_data.motor2_cur = 0;
    status_data.vin = 0;
    status_data.set_cur_threshold = 0;

    status_data_last.key1_state = status_data.key1_state;
    status_data_last.key2_state = status_data.key2_state;
    status_data_last.key3_state = status_data.key3_state;
    status_data_last.key4_state = status_data.key4_state;

    status_data_last.contact1_state = status_data.contact1_state;
    status_data_last.contact2_state = status_data.contact2_state;
    status_data_last.contact3_state = status_data.contact3_state;

    status_data_last.motor1_cur = status_data.motor1_cur;
    status_data_last.motor2_cur = status_data.motor2_cur;

    status_data.current_k1 = get_current_k1_state();
    status_data.current_k2 = get_current_k2_state();
    status_data.current_k3 = get_current_k3_state();
    status_data.current_k4 = get_current_k4_state();

}

uint32_t current_key_to_value(uint32_t max_current, uint32_t min_current)
{
  uint8_t current_level = 0;
  current_level = (status_data.current_k1 << 3) |
                 (status_data.current_k2 << 2) |
                 (status_data.current_k3 << 1) |
                 (status_data.current_k4 << 0);
  return ((max_current - min_current) * current_level) / 16 + min_current;
}

void flash_led_set(uint8_t state)
{
  if(state == 0)
  {
    HAL_GPIO_WritePin(FLASH_LED_GPIO_Port, FLASH_LED_Pin, GPIO_PIN_RESET);
    log_action("flash led off");
  }
  else
  {
    HAL_GPIO_WritePin(FLASH_LED_GPIO_Port, FLASH_LED_Pin, GPIO_PIN_SET);
    log_action("flash led on");
  }
  
}

void fcn_led1_set(uint8_t state)
{
  if(state == 0)
  {
    HAL_GPIO_WritePin(FCN_LED1_GPIO_Port, FCN_LED1_Pin, GPIO_PIN_SET);
    log_action("fcn led1 on");
  }
  else
  {
    HAL_GPIO_WritePin(FCN_LED1_GPIO_Port, FCN_LED1_Pin, GPIO_PIN_RESET);
    log_action("fcn led1 off");
  }
}

void em1_enable_set(uint8_t state)
{
  if(state == 1)
  {
    HAL_GPIO_WritePin(EM1_ENABLE_GPIO_Port, EM1_ENABLE_Pin, GPIO_PIN_RESET);
    log_action("em1 enable on");
  }
  else
  {
    HAL_GPIO_WritePin(EM1_ENABLE_GPIO_Port, EM1_ENABLE_Pin, GPIO_PIN_SET);
    log_action("em1 enable off");
  }
}

void em2_enable_set(uint8_t state)
{
  if(state == 1)
  {
    HAL_GPIO_WritePin(EM2_ENABLE_GPIO_Port, EM2_ENABLE_Pin, GPIO_PIN_RESET);
    log_action("em2 enable on");
  }
  else
  {
    HAL_GPIO_WritePin(EM2_ENABLE_GPIO_Port, EM2_ENABLE_Pin, GPIO_PIN_SET);
    log_action("em2 enable off");
  }
}


void fault_out_set(uint8_t state)
{
  if(state == 1)
  {
    // HAL_GPIO_WritePin(FAULT_GPIO_Port, FAULT_Pin, GPIO_PIN_RESET);
    fcn_led1_set(1);
    log_action("fault out on");
  }
  else
  {
    // HAL_GPIO_WritePin(FAULT_GPIO_Port, FAULT_Pin, GPIO_PIN_SET);
    fcn_led1_set(0);
    log_action("fault out off");
  }
}

void door_status_led_set(uint8_t state)
{

  if(state == 0)
  {
    HAL_GPIO_WritePin(FAULT_GPIO_Port, FAULT_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(DOOR_STATUS_LED_GPIO_Port, DOOR_STATUS_LED_Pin, GPIO_PIN_SET);
    log_action("fault out on");
  }
  else
  {
    HAL_GPIO_WritePin(FAULT_GPIO_Port, FAULT_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(DOOR_STATUS_LED_GPIO_Port, DOOR_STATUS_LED_Pin, GPIO_PIN_RESET);
    log_action("fault out off");
  }
}

void motor1_stop(void)
{
	HAL_GPIO_WritePin(M1_IN1_GPIO_Port, M1_IN1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(M1_IN2_GPIO_Port, M1_IN2_Pin, GPIO_PIN_SET);
	osDelay(MOTOR_BRAKE_TIME_MS);
  HAL_GPIO_WritePin(M1_IN1_GPIO_Port, M1_IN1_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(M1_IN2_GPIO_Port, M1_IN2_Pin, GPIO_PIN_RESET);
}

void motor1_forward(void)
{

  cur_sample_delay_set(CUR_SAMPLE_DELAY_TIME);
  motor1_stop();
  osDelay(MOTOR_BRAKE_TIME_MS);
  HAL_GPIO_WritePin(M1_IN1_GPIO_Port, M1_IN1_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(M1_IN2_GPIO_Port, M1_IN2_Pin, GPIO_PIN_RESET);
  log_action("motor1 forward");
}

void motor1_reverse(void)
{
  cur_sample_delay_set(CUR_SAMPLE_DELAY_TIME);
  motor1_stop();
  osDelay(MOTOR_BRAKE_TIME_MS);
  HAL_GPIO_WritePin(M1_IN1_GPIO_Port, M1_IN1_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(M1_IN2_GPIO_Port, M1_IN2_Pin, GPIO_PIN_SET);
  log_action("motor1 reverse");
}

void motor2_stop(void)
{
	HAL_GPIO_WritePin(M2_IN1_GPIO_Port, M2_IN1_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(M2_IN2_GPIO_Port, M2_IN2_Pin, GPIO_PIN_SET);
	osDelay(MOTOR_BRAKE_TIME_MS);
  HAL_GPIO_WritePin(M2_IN1_GPIO_Port, M2_IN1_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(M2_IN2_GPIO_Port, M2_IN2_Pin, GPIO_PIN_RESET);
}

void motor2_forward(void)
{
  cur_sample_delay_set(CUR_SAMPLE_DELAY_TIME);
  motor2_stop();
  osDelay(MOTOR_BRAKE_TIME_MS);
  HAL_GPIO_WritePin(M2_IN1_GPIO_Port, M2_IN1_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(M2_IN2_GPIO_Port, M2_IN2_Pin, GPIO_PIN_RESET);
  log_action("motor2 forward");
}

void motor2_reverse(void)
{
  cur_sample_delay_set(CUR_SAMPLE_DELAY_TIME);
  motor2_stop();
  osDelay(MOTOR_BRAKE_TIME_MS);
  HAL_GPIO_WritePin(M2_IN1_GPIO_Port, M2_IN1_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(M2_IN2_GPIO_Port, M2_IN2_Pin, GPIO_PIN_SET);
  log_action("motor2 reverse");
}


GPIO_PinState io_level_filt(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
  uint8_t temp = 0;
  uint8_t i = 0;

  for (i = 0; i < IO_LEVEL_FILT_TIMES; i++)
  {
    if(HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_RESET)
    {
      temp++;
    }
    osDelay(IO_LEVEL_FILT_WAIT_TIME_MS);
  }

  if(temp == IO_LEVEL_FILT_TIMES)
  {
    return GPIO_PIN_RESET;
  }
  else
  {                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             
    return GPIO_PIN_SET;
  }
}

bool get_current_k1_state(void)
{
  if (HAL_GPIO_ReadPin(CURRENT_K1_Port, CURRENT_K1_Pin) == GPIO_PIN_SET)
  {
    return true;
  }
  else
  {
    return false;
  }
}

bool get_current_k2_state(void)
{
  if (HAL_GPIO_ReadPin(CURRENT_K2_Port, CURRENT_K2_Pin) == GPIO_PIN_SET)
  {
    return true;
  }
  else
  {
    return false;
  }
}

bool get_current_k3_state(void)
{
  if (HAL_GPIO_ReadPin(CURRENT_K3_Port, CURRENT_K3_Pin) == GPIO_PIN_SET)
  {
    return true;
  }
  else
  {
    return false;
  }
}

bool get_current_k4_state(void)
{
  if (HAL_GPIO_ReadPin(CURRENT_K4_Port, CURRENT_K4_Pin) == GPIO_PIN_SET)
  {
    return true;
  }
  else
  {
    return false;
  }
}


bool get_key1_state(void)
{
  if(io_level_filt(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET)
  {
    return true;
  }
  else
  {
    return false;
  }
}

bool get_key2_state(void)
{
  if(io_level_filt(KEY2_GPIO_Port, KEY2_Pin) == GPIO_PIN_RESET)
  {
    return true;
  }
  else
  {
    return false;
  }
}

bool get_key3_state(void)
{
  if(io_level_filt(KEY3_GPIO_Port, KEY3_Pin) == GPIO_PIN_RESET)
  {
    return true;
  }
  else
  {
    return false;
  }
}

bool get_key4_state(void)
{
  if(io_level_filt(KEY4_GPIO_Port, KEY4_Pin) == GPIO_PIN_RESET)
  {
    return true;
  }
  else
  {
    return false;
  }
}

bool get_contact1_state(void)
{
  if(io_level_filt(CONTACT1_GPIO_Port, CONTACT1_Pin) == GPIO_PIN_RESET)
  {
    return true;
  }
  else
  {
    return false;
  }
}

bool get_contact2_state(void)
{
  if(io_level_filt(CONTACT2_GPIO_Port, CONTACT2_Pin) == GPIO_PIN_RESET)
  {
    return true;
  }
  else
  {
    return false;
  }
}

bool get_contact3_state(void)
{
  if(io_level_filt(CONTACT3_GPIO_Port, CONTACT3_Pin) == GPIO_PIN_RESET)
  {
    return true;
  }
  else
  {
    return false;
  }
}

uint32_t get_motor1_cur(void)
{
  return status_data.motor1_cur;
}

uint32_t get_motor2_cur(void)
{
  return status_data.motor2_cur;
}

uint32_t get_vin(void)
{
  return status_data.vin;
}

uint32_t get_set_cur_threshold(void)
{
  return status_data.set_cur_threshold;
}

void vin_and_set_cur_threshold_updata(void)
{
    uint32_t adc1_value[2] = {0};
    uint32_t adc1_value_sum[2] = {0};
    uint8_t i;

    for(i = 0; i < ADC1_FILTER_TIMES; i++)
    {

        adc1_get_value_2ch(adc1_value);
        adc1_value_sum[0] += adc1_value[0];
        adc1_value_sum[1] += adc1_value[1];
        osDelay(1);         // ?
    }

    status_data.vin = adc_to_vin((uint16_t)(adc1_value_sum[1] / ADC1_FILTER_TIMES));
    // status_data.set_cur_threshold = adc_to_set_cur_threshold((uint16_t)(adc1_value_sum[0] / ADC1_FILTER_TIMES));
    status_data.current_k1 = get_current_k1_state();
    status_data.current_k2 = get_current_k2_state();
    status_data.current_k3 = get_current_k3_state();
    status_data.current_k4 = get_current_k4_state();
    status_data.set_cur_threshold = current_key_to_value(CURRENT_THRESHOLD_MAX, CURRENT_THRESHOLD_MIN);

}

void motor1_cur_and_motor2_cur_updata(void)
{
   uint32_t adc2_value[2] = {0};
   uint32_t adc2_value_sum[2] = {0};
   uint8_t i;

   for(i = 0; i < ADC2_FILTER_TIMES; i++)
   {
       adc2_value[0] = 0;
       adc2_value[1] = 0;

       adc2_get_value_2ch(adc2_value);
       
       adc2_value_sum[0] += adc2_value[0];
       adc2_value_sum[1] += adc2_value[1];

       osDelay(1);         // ?
   }



  if(cur_sample_delay_get() == 0)
  {
    status_data.motor1_cur = adc_to_cur(adc2_value_sum[0] / ADC2_FILTER_TIMES);
    status_data.motor2_cur = adc_to_cur(adc2_value_sum[1] / ADC2_FILTER_TIMES);
  }
  else
  {
    cur_sample_delay_dec();
  }
   


}

bool adc1_get_value(uint32_t *value)
{
  if(HAL_ADC_Start(&hadc1) == HAL_OK)
  {
    
    if(HAL_ADC_PollForConversion(&hadc1, 1000) == HAL_OK)
    {
      value[0] = HAL_ADC_GetValue(&hadc1);
      return true;
    }
    else
    {
      return false;
    }
  }
  else
  {
    return false;
  }
}

bool adc2_get_value(uint32_t *value)
{
 if(HAL_ADC_Start(&hadc2) == HAL_OK)
 {
   if(HAL_ADC_PollForConversion(&hadc2, 1000) == HAL_OK)
   {
     *value = HAL_ADC_GetValue(&hadc2);
     return true;
   }
   else
   {
     return false;
   }
 }
 else
 {
   return false;
 }
}

void adc1_get_value_2ch(uint32_t *value)
{
  
  uint16_t temp1 = 0;
  uint16_t temp2 = 0;

  if(HAL_ADC_Start(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }
  else
  {
    if(HAL_ADC_PollForConversion(&hadc1, 1000) == HAL_OK)
    {
      temp1 = HAL_ADC_GetValue(&hadc1);

      if(HAL_ADC_PollForConversion(&hadc1, 1000) == HAL_OK)
      {
        temp2 = HAL_ADC_GetValue(&hadc1);

        value[0] = temp1;
        value[1] = temp2;
      }
    }
    HAL_ADC_Stop(&hadc1);
  }
}

void adc2_get_value_2ch(uint32_t *value)
{
   
   uint16_t temp1 = 0;
   uint16_t temp2 = 0;
 
   if(HAL_ADC_Start(&hadc2) != HAL_OK)
   {
     Error_Handler();
   }
   else
   {
     if(HAL_ADC_PollForConversion(&hadc2, 1000) == HAL_OK)
     {
       temp1 = HAL_ADC_GetValue(&hadc2);
 
       if(HAL_ADC_PollForConversion(&hadc2, 1000) == HAL_OK)
       {
         temp2 = HAL_ADC_GetValue(&hadc2);
 
         value[0] = temp1;
         value[1] = temp2;
       }
     }
     HAL_ADC_Stop(&hadc2);
   }
}

bool is_key1_trigger(void)
{
  status_data.key1_state = get_key1_state();
  if(status_data.key1_state != status_data_last.key1_state)
  {
    status_data_last.key1_state = status_data.key1_state;
    log_action("key1 trigger");
    return true;
  }
  else
  {
    return false;
  }
}

bool is_key2_trigger(void)
{
  status_data.key2_state = get_key2_state();
  if(status_data.key2_state != status_data_last.key2_state)
  {
    status_data_last.key2_state = status_data.key2_state;
    log_action("key2 trigger");
    return true;
  }
  else
  {
    return false;
  }
}

bool is_key3_trigger(void)
{
    status_data.key3_state = get_key3_state();
    if(status_data.key3_state != status_data_last.key3_state)
    {
        status_data_last.key3_state = status_data.key3_state;
        log_action("key3 trigger");
        return true;
    }
    else
    {
        return false;
    }
}

bool is_key4_trigger(void)
{
    status_data.key4_state = get_key4_state();
    if(status_data.key4_state != status_data_last.key4_state)
    {
        status_data_last.key4_state = status_data.key4_state;
        log_action("key4 trigger");
        return true;
    }
    else
    {
        return false;
    }
}

bool is_contact1_trigger(void)
{
    status_data.contact1_state = get_contact1_state();
    if(status_data.contact1_state != status_data_last.contact1_state)
    {
        status_data_last.contact1_state = status_data.contact1_state;
        log_action("contact1 trigger");
        return true;
    }
    else
    {
        return false;
    }
}

bool is_contact2_trigger(void)
{
    status_data.contact2_state = get_contact2_state();
    if(status_data.contact2_state != status_data_last.contact2_state)
    {
        status_data_last.contact2_state = status_data.contact2_state;
        log_action("contact2 trigger");
        return true;
    }
    else
    {
        return false;
    }
}

bool is_contact3_trigger(void)
{
    status_data.contact3_state = get_contact3_state();
    if(status_data.contact3_state != status_data_last.contact3_state)
    {
        status_data_last.contact3_state = status_data.contact3_state;
        log_action("contact3 trigger");
        return true;
    }
    else
    {
        return false;
    }
}

/**
 * @brief this function will convert adc value to current
 *     adc value range: 0 ~ 4096
 *    current range: 0 ~ 3300 mA
 * 
 * @param value 
 * @return uint16_t 
 */

uint16_t adc_to_cur(uint16_t value)
{
  uint16_t res = 0;

  // unit: mA

  res = (uint16_t)(value * 3300 / 4096);

  return res;
}



/**
 * @brief this function will convert adc value to vin
 *      adc value range: 0 ~ 4096
 *     vin range: 1.4 ~ 73.1 V
 * 
 * @param value 
 * @return uint16_t 
 */

uint16_t adc_to_vin(uint16_t value)
{
  uint16_t res = 0;

  if (value < 2000)
  {
    res = 0;
  }
  else
  {
    res = (uint16_t)(value * 1751 / 100) + 1400;
  }
  return res;
}

/**
 * @brief this function will convert adc value to set current threshold
 *       adc value range: 0 ~ 4096
 *      set current threshold range: 500 ~ 5000 mA
 * @param value   adc value
 * @return uint16_t 
 */

uint16_t adc_to_set_cur_threshold(uint16_t value)
{
  uint16_t res = 0;

  // res = (((value * 11000 / 4096) - 1000) * 3 / 10) + 2000;
  res = (((value * 11000 / 4096) - 1000) * 45 / 100) + 500;
  return res;
}

void monitor_updata(void)
{
    
      printf("DATA:%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\r\n", 
            status_data.key1_state, status_data.key2_state, status_data.key3_state, status_data.key4_state, \
            status_data.contact1_state, status_data.contact2_state, status_data.contact3_state, \
            status_data.motor1_cur, status_data.motor2_cur, status_data.vin, status_data.set_cur_threshold);
      
}



void debug_bypass_cur_monitor(void)
{
  status_data.motor1_cur = 10;
  status_data.motor2_cur = 10;
  status_data.set_cur_threshold = 100;
}

/**
 * @brief this function will updata status_data
 *        this function must be called in a loop and priority must be higher than ctrl_logic
 */

void status_updata(void)
{
  if (HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET)
  {
    status_data.key1_state = true;
  }
  else
  {
    status_data.key1_state = false;
  }

  if (HAL_GPIO_ReadPin(KEY2_GPIO_Port, KEY2_Pin) == GPIO_PIN_RESET)
  {
    status_data.key2_state = true;
  }
  else
  {
    status_data.key2_state = false;
  }

  if (HAL_GPIO_ReadPin(KEY3_GPIO_Port, KEY3_Pin) == GPIO_PIN_RESET)
  {
    status_data.key3_state = true;
  }
  else
  {
    status_data.key3_state = false;
  }

  if (HAL_GPIO_ReadPin(KEY4_GPIO_Port, KEY4_Pin) == GPIO_PIN_RESET)
  {
    status_data.key4_state = true;
  }
  else
  {
    status_data.key4_state = false;
  }

  if (HAL_GPIO_ReadPin(CONTACT1_GPIO_Port, CONTACT1_Pin) == GPIO_PIN_RESET)
  {
    status_data.contact1_state = true;
  }
  else
  {
    status_data.contact1_state = false;
  }

  if (HAL_GPIO_ReadPin(CONTACT2_GPIO_Port, CONTACT2_Pin) == GPIO_PIN_RESET)
  {
    status_data.contact2_state = true;
  }
  else
  {
    status_data.contact2_state = false;
  }

  if (HAL_GPIO_ReadPin(CONTACT3_GPIO_Port, CONTACT3_Pin) == GPIO_PIN_RESET)
  {
    status_data.contact3_state = true;
  }
  else
  {
    status_data.contact3_state = false;
  }

  motor1_cur_and_motor2_cur_updata();
  vin_and_set_cur_threshold_updata();

}


