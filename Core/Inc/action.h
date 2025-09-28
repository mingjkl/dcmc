#ifndef _ACTION_H_
#define _ACTION_H_


#include "main.h"
#include "cmsis_os.h"

struct status_data_s
{
  bool key1_state;              
  bool key2_state;
  bool key3_state;
  bool key4_state;
  bool contact1_state;
  bool contact2_state;
  bool contact3_state;
  uint16_t motor1_cur;
  uint16_t motor2_cur;
  uint16_t vin;
  uint16_t set_cur_threshold;
  bool current_k1;
  bool current_k2;
  bool current_k3;
  bool current_k4;
};

void flash_led_set(uint8_t state);
void fcn_led1_set(uint8_t state);
void em1_enable_set(uint8_t state);
void em2_enable_set(uint8_t state);
void fault_out_set(uint8_t state);
void door_status_led_set(uint8_t state);
void motor1_stop(void);
void motor1_forward(void);
void motor1_reverse(void);
void motor2_stop(void);
void motor2_forward(void);
void motor2_reverse(void);
bool get_key1_state(void);
bool get_key2_state(void);
bool get_key3_state(void);
bool get_key4_state(void);
bool get_contact1_state(void);
bool get_contact2_state(void);
bool get_contact3_state(void);
bool get_current_k1_state(void);
bool get_current_k2_state(void);
bool get_current_k3_state(void);
bool get_current_k4_state(void);

void status_updata(void);
bool adc1_get_value(uint32_t *value);
bool adc2_get_value(uint32_t *value);
void adc1_get_value_2ch(uint32_t *value);
void adc2_get_value_2ch(uint32_t *value);
uint16_t adc_to_cur(uint16_t value);
uint16_t adc_to_vin(uint16_t value);
uint16_t adc_to_set_cur_threshold(uint16_t value);
void monitor_updata(void);

void status_init(void);
bool is_key1_trigger(void);
bool is_key2_trigger(void);
bool is_key3_trigger(void);
bool is_key4_trigger(void);
bool is_contact1_trigger(void);
bool is_contact2_trigger(void);
bool is_contact3_trigger(void);

void door_status_led_set(uint8_t state);

#endif // _ACTION_H_