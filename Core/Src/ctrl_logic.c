


#include "main.h"
#include "ctrl_logic.h"
#include "action.h"
#include "log.h"






#define EM_UNLOCK_TIME_MS 200       // motor action delay time after em unlock, unit: ms

#define MOTOR_RUN_TIMEOUT 15     // a threshold to detect motor run timeout, unit: s 
#define AUTO_CLOSE_TIME 1800     // time to auto close door, unit: s

uint32_t front_door_auto_close_tick = 0;
uint32_t rear_door_auto_close_tick = 0;
uint32_t front_door_auto_open_tick = 0;
uint32_t rear_door_auto_open_tick = 0;


enum work_logic_mode_e work_logic_mode = WORK_LOGIC_MODE_INIT;

struct motor_status_s front_motor = MOTOR_STATUS_DEFAULT;
struct motor_status_s rear_motor = MOTOR_STATUS_DEFAULT;


//void motor1_slow_ramp_stop(void)
//{
//    uint8_t i = 0;

//    if(get_front_motor_cur_dir() == MOTOR_DIRECTION_FORWARD)
//    {
//        for(i = 0; i < 10; i++)
//        {
//            HAL_GPIO_WritePin(M1_IN2_GPIO_Port, M1_IN2_Pin, GPIO_PIN_SET);
//            osDelay(10 - i);
//            HAL_GPIO_WritePin(M1_IN2_GPIO_Port, M1_IN2_Pin, GPIO_PIN_RESET);
//            osDelay(i);
//        }
//        HAL_GPIO_WritePin(M1_IN2_GPIO_Port, M1_IN2_Pin, GPIO_PIN_RESET);
//        
//    }
//    else if(get_front_motor_cur_dir() == MOTOR_DIRECTION_REVERSE)
//    {
//        for(i = 0; i < 10; i++)
//        {
//            HAL_GPIO_WritePin(M1_IN1_GPIO_Port, M1_IN1_Pin, GPIO_PIN_SET);
//            osDelay(10 - i);
//            HAL_GPIO_WritePin(M1_IN1_GPIO_Port, M1_IN1_Pin, GPIO_PIN_RESET);
//            osDelay(i);
//        }
//        HAL_GPIO_WritePin(M1_IN1_GPIO_Port, M1_IN1_Pin, GPIO_PIN_RESET);
//    }
//}

//void motor2_slow_ramp_stop(void)
//{
//    uint8_t i = 0;

//    if(get_rear_motor_cur_dir() == MOTOR_DIRECTION_FORWARD)
//    {
//        for(i = 0; i < 10; i++)
//        {
//            HAL_GPIO_WritePin(M2_IN2_GPIO_Port, M2_IN2_Pin, GPIO_PIN_SET);
//            osDelay(10 - i);
//            HAL_GPIO_WritePin(M2_IN2_GPIO_Port, M2_IN2_Pin, GPIO_PIN_RESET);
//            osDelay(i);
//        }
//        HAL_GPIO_WritePin(M2_IN2_GPIO_Port, M2_IN2_Pin, GPIO_PIN_RESET);
//        
//    }
//    else if(get_rear_motor_cur_dir() == MOTOR_DIRECTION_REVERSE)
//    {
//        for(i = 0; i < 10; i++)
//        {
//            HAL_GPIO_WritePin(M2_IN1_GPIO_Port, M2_IN1_Pin, GPIO_PIN_SET);
//            osDelay(10 - i);
//            HAL_GPIO_WritePin(M2_IN1_GPIO_Port, M2_IN1_Pin, GPIO_PIN_RESET);
//            osDelay(i);
//        }
//        HAL_GPIO_WritePin(M2_IN1_GPIO_Port, M2_IN1_Pin, GPIO_PIN_RESET);
//    }
//}


void front_motor_work_time_increase(void)
{
    if (front_motor.is_working == true)
        front_motor.work_time_ms+=50;
}

void rear_motor_work_time_increase(void)
{
    if (rear_motor.is_working == true)
        rear_motor.work_time_ms+=50;
}

uint32_t get_front_motor_work_time(void)
{
    return front_motor.work_time_ms;
}

uint32_t get_rear_motor_work_time(void)
{
    return rear_motor.work_time_ms;
}

void front_motor_work_time_clear(void)
{
    front_motor.work_time_ms = 0;
}

void rear_motor_work_time_clear(void)
{
    rear_motor.work_time_ms = 0;
}

bool is_front_motor_working(void)
{
    return front_motor.is_working;
}

bool is_rear_motor_working(void)
{
    return rear_motor.is_working;
}

void set_front_motor_working(bool is_working)
{
    front_motor.is_working = is_working;
}

void set_rear_motor_working(bool is_working)
{
    rear_motor.is_working = is_working;
}

enum motor_direction_e get_front_motor_unlock_dir(void)
{
    return front_motor.unlock_dir;
}

enum motor_direction_e get_rear_motor_unlock_dir(void)
{
    return rear_motor.unlock_dir;
}

void set_front_motor_unlock_dir(enum motor_direction_e dir)
{
    front_motor.unlock_dir = dir;
}

void set_rear_motor_unlock_dir(enum motor_direction_e dir)
{
    rear_motor.unlock_dir = dir;
}

enum motor_direction_e get_front_motor_cur_dir(void)
{
    return front_motor.cur_dir;
}

enum motor_direction_e get_rear_motor_cur_dir(void)
{
    return rear_motor.cur_dir;
}

void set_front_motor_cur_dir(enum motor_direction_e dir)
{
    front_motor.cur_dir = dir;
}

void set_rear_motor_cur_dir(enum motor_direction_e dir)
{
    rear_motor.cur_dir = dir;
}

bool is_acd_contact_connect(void)
{
    return get_contact1_state();
}

bool is_front_door_contact_connect(void)
{
    return get_contact2_state();
}

bool is_rear_door_contact_connect(void)
{
    return get_contact3_state();
}

bool is_all_door_close(void)
{
    if(get_front_motor_cur_dir() == MOTOR_DIRECTION_REVERSE &&
        get_rear_motor_cur_dir() == MOTOR_DIRECTION_REVERSE)
        {
            return true;
        }
        else
        {
            return false;
        }
}

bool is_front_key_interface_change(void)
{
    if(is_key1_trigger() || is_key2_trigger())
    {
        log_ctrl("front_key_interface_change");
        return true;
    }
    else
    {
        return false;
    }
}

bool is_rear_key_interface_change(void)
{
    if(is_key3_trigger() || is_key4_trigger())
    {
        log_ctrl("rear_key_interface_change");
        return true;
    }
    else
    {
        return false;
    }
}

void front_door_em_lock(void)
{
    em2_enable_set(1);
    log_ctrl("front_door_em_lock");
}

void front_door_em_unlock(void)
{
    em2_enable_set(0);
    log_ctrl("front_door_em_unlock");
}

void rear_door_em_lock(void)
{
    em1_enable_set(1);
    log_ctrl("rear_door_em_lock");
}

void rear_door_em_unlock(void)
{
    em1_enable_set(0);
    log_ctrl("rear_door_em_unlock");
}

void front_door_open(void)
{
    set_front_motor_cur_dir(MOTOR_DIRECTION_FORWARD);
    set_front_motor_working(true);
    front_motor_work_time_clear();
    front_door_em_unlock();
    osDelay(EM_UNLOCK_TIME_MS);
    motor1_forward();
    log_ctrl("front_door_open");
    
}

void front_door_close(void)
{

    set_front_motor_cur_dir(MOTOR_DIRECTION_REVERSE);
    set_front_motor_working(true);
    front_motor_work_time_clear();
    motor1_reverse();
    front_door_em_lock();
    log_ctrl("front_door_close");

}


/**
 * @brief This function is used to open rear door.
 *     It will set motor direction, start motor, unlock em lock, and set motor working flag.
 * 
 */
void rear_door_open(void)
{

    set_rear_motor_cur_dir(MOTOR_DIRECTION_FORWARD);       // set motor direction
    set_rear_motor_working(true);                          // set motor working flag
    rear_motor_work_time_clear();                          // clear motor working time
    rear_door_em_unlock();                                 // unlock em lock
    osDelay(EM_UNLOCK_TIME_MS);     
    motor2_forward();                                       // start motor
    log_ctrl("front_door_open");

}


/**
 * @brief This function is used to close rear door.
 * 
 */

void rear_door_close(void)
{

    set_rear_motor_cur_dir(MOTOR_DIRECTION_REVERSE);    // set motor direction
    set_rear_motor_working(true);                       // set motor working flag
    rear_motor_work_time_clear();                       // clear motor working time
    motor2_reverse();                                   // start motor
    rear_door_em_lock();                                // lock em lock
    log_ctrl("rear_door_close");

}

void front_door_stop(void)
{
    set_front_motor_working(false);
    motor2_stop();
}

void rear_door_stop(void)
{
    set_rear_motor_working(false);
    motor1_stop();
}

void front_door_auto_clock_tick_clear(void)
{
    front_door_auto_close_tick = 0;
}

void rear_door_auto_clock_tick_clear(void)
{
    rear_door_auto_close_tick = 0;
}

uint32_t get_front_door_auto_close_tick(void)
{
    return front_door_auto_close_tick;
}

uint32_t get_rear_door_auto_clock_tick(void)
{
    return rear_door_auto_close_tick;
}

void front_door_auto_close_tick_increase(void)
{
    front_door_auto_close_tick+=50;
}

void rear_door_auto_clock_tick_increase(void)
{
    rear_door_auto_close_tick+=50;
}

void front_door_auto_open_tick_clear(void)
{
    front_door_auto_open_tick = 0;
}

void rear_door_auto_open_tick_clear(void)
{
    rear_door_auto_open_tick = 0;
}

uint32_t get_front_door_auto_open_tick(void)
{
    return front_door_auto_open_tick;
}

uint32_t get_rear_door_auto_open_tick(void)
{
    return rear_door_auto_open_tick;
}

void front_door_auto_open_tick_increase(void)
{
    front_door_auto_open_tick++;
}

void rear_door_auto_open_tick_increase(void)
{
    rear_door_auto_open_tick++;
}

bool is_front_door_oc_lock(void)
{
    return front_motor.is_oc_lock;
}

bool is_rear_door_oc_lock(void)
{
    return rear_motor.is_oc_lock;
}

void front_door_oc_lock(void)
{
    motor1_stop();
    front_motor.is_oc_lock = true;
}

void front_door_oc_unlock(void)
{
    front_motor.is_oc_lock = false;
}

void rear_door_oc_lock(void)
{
    motor2_stop();
    rear_motor.is_oc_lock = true;
}

void rear_door_oc_unlock(void)
{
    rear_motor.is_oc_lock = false;
}

/**
 * @brief This function is used to monitor motor current.
 *       If motor current is greater than threshold, lock motor output and set fault output.
 *      This function is called in 1ms task loop.
 *      
 */

void motor_cur_monitor(void)
{
    uint32_t front_motor_cur = get_motor1_cur();
    uint32_t rear_motor_cur = get_motor2_cur();

    uint32_t threshold_cur = get_set_cur_threshold();

    if(front_motor_cur > threshold_cur)  // 触发过载保护
    {
        front_door_oc_lock();   // 锁定前面电机

        log_ctrl("front_motor_cur > threshold_cur");

        if (get_front_motor_cur_dir() == MOTOR_DIRECTION_FORWARD)      // 设置解锁后电机的运动方向
        {
            set_front_motor_unlock_dir(MOTOR_DIRECTION_REVERSE);
            log_ctrl("set_front_motor_unlock_dir(MOTOR_DIRECTION_REVERSE)");
        }
        else
        {
            set_front_motor_unlock_dir(MOTOR_DIRECTION_FORWARD);
            log_ctrl("set_front_motor_unlock_dir(MOTOR_DIRECTION_FORWARD)");
        }

        if (work_logic_mode == WORK_LOGIC_MODE_NORMAL)      // 正常模式下触发过载保护输出故障
        {
            fault_out_set(1);
        }

        if(work_logic_mode == WORK_LOGIC_AIRC_DISCONN)      // 空调断开模式下触发过载保护
        {
            work_logic_mode = WORK_LOGIC_MODE_INIT_FAIL;
        }
    }

    // 逻辑同上

    if(rear_motor_cur > threshold_cur)
    {
        rear_door_oc_lock(); 
        log_ctrl("rear_motor_cur > threshold_cur");
        if (get_rear_motor_cur_dir() == MOTOR_DIRECTION_FORWARD)
        {
            set_rear_motor_unlock_dir(MOTOR_DIRECTION_REVERSE);
            log_ctrl("set_rear_motor_unlock_dir(MOTOR_DIRECTION_REVERSE)");
        }
        else
        {
            set_rear_motor_unlock_dir(MOTOR_DIRECTION_FORWARD);
            log_ctrl("set_rear_motor_unlock_dir(MOTOR_DIRECTION_FORWARD)");
        }

        if(work_logic_mode == WORK_LOGIC_MODE_NORMAL)
        {
            fault_out_set(1);
        }

        if(work_logic_mode == WORK_LOGIC_AIRC_DISCONN)
        {
            work_logic_mode = WORK_LOGIC_MODE_INIT_FAIL;
        }
    }
}

void set_front_motor_output_fault(void)
{
    front_motor.output_fault = true;
    fault_out_set(1);
    log_ctrl("set_front_motor_output_fault");
}

void set_rear_motor_output_fault(void)
{
    rear_motor.output_fault = true;
    fault_out_set(1);
    log_ctrl("set_rear_motor_output_fault");
}

bool is_front_motor_output_fault(void)
{
    return front_motor.output_fault;
}

bool is_rear_motor_output_fault(void)
{
    return rear_motor.output_fault;
}

void motor_fault_monitor(void)  // 此函数也没有被调用
{
    // This function is used to monitor status of motor output fault.
    // If motor output fault is detected, stop motor and set fault output.
    // This function is called in 1ms task loop.

    if(get_front_motor_work_time() > MOTOR_WORKING_TIMEOUT_MS)
    {
        front_motor.is_working_timeout = true;
        log_ctrl("front_motor.is_working_timeout = true");
    }
    else
    {
        front_motor_work_time_increase();

        if (get_front_motor_work_time() % 1000 == 0 && get_front_motor_work_time() != 0)
        {
            printf("front motor work time %d\r\n", get_front_motor_work_time() / 1000);
        }
    }

    if(get_rear_motor_work_time() > MOTOR_WORKING_TIMEOUT_MS)
    {
        rear_motor.is_working_timeout = true;
        log_ctrl("rear_motor.is_working_timeout = true");
    }
    else
    {
        rear_motor_work_time_increase();

        if (get_rear_motor_work_time() % 1000 == 0 && get_rear_motor_work_time() != 0)
        {
            printf("rear motor work time %d\r\n", get_rear_motor_work_time() / 1000);
        }
    }

    if(work_logic_mode == WORK_LOGIC_MODE_INIT)
    {

        printf("init mode\r\n");

        if((front_motor.is_working_timeout == true) || (rear_motor.is_working_timeout == true))
        {
            if((is_front_door_contact_connect() == true) && (is_rear_door_contact_connect() == true))
            {
                front_motor.is_working = false;
                front_motor.is_working_timeout = false;
                front_motor_work_time_clear();
                front_door_stop();

                rear_motor.is_working = false;
                rear_motor.is_working_timeout = false;
                rear_motor_work_time_clear();
                rear_door_stop();

                work_logic_mode = WORK_LOGIC_MODE_NORMAL;

                log_ctrl("work_logic_mode init to normal");
            }
            else
            {
                if(is_front_door_contact_connect() == false)
                {
                    front_motor.is_working = false;
                    front_motor.is_working_timeout = false;
                    front_motor_work_time_clear();
                    front_door_stop();

                    set_front_motor_output_fault();

                    log_ctrl("front door can not close in init status, set_front_motor_output_fault()");
                }
                // else
                // {
                //     work_logic_mode = WORK_LOGIC_MODE_NORMAL;  // for debug
                //     // when rear door contact is not connected, front door can not close, but rear door can still work.
                // }

                if(is_rear_door_contact_connect() == false)
                {
                    rear_motor.is_working = false;
                    rear_motor.is_working_timeout = false;
                    rear_motor_work_time_clear();
                    rear_door_stop();

                    set_rear_motor_output_fault();

                    log_ctrl("rear door can not close in init status, set_rear_motor_output_fault()");
                }
                // else
                // {
                //     work_logic_mode = WORK_LOGIC_MODE_NORMAL;   // for debug
                //     // when front door contact is not connected, rear door can not close, but front door can still work.
                // }


            }
        }
    }

    if(work_logic_mode == WORK_LOGIC_MODE_NORMAL)
    {
        if(front_motor.is_working_timeout == true)
        {
            

            front_motor.is_working = false;
            front_motor.is_working_timeout = false;
            front_motor_work_time_clear();

            // when set front door to close, but front door contact is not connected, set front door output fault

            if((is_front_door_contact_connect() == false)   
                && (front_motor.cur_dir == MOTOR_DIRECTION_REVERSE))
            {
                set_front_motor_output_fault();
                front_door_stop();
                log_ctrl("when set front door to close, but front door contact is not connected, set front door output fault");
            }

            // when set front door to open, but front door contact is still connected, set front door output fault

            if((is_front_door_contact_connect() == true)
                && (front_motor.cur_dir == MOTOR_DIRECTION_FORWARD))
            {
                set_front_motor_output_fault();
                front_door_stop();
                log_ctrl("when set front door to open, but front door contact is still connected, set front door output fault");
            }
        }

        if(rear_motor.is_working_timeout == true)
        {
            rear_motor.is_working = false;
            rear_motor.is_working_timeout = false;
            rear_motor_work_time_clear();

            // when set rear door to close, but rear door contact is not connected, set rear door output fault

            if(is_rear_door_contact_connect() == false
                && (rear_motor.cur_dir == MOTOR_DIRECTION_REVERSE))
            {
                set_rear_motor_output_fault();
                rear_door_stop();
                log_ctrl("when set rear door to close, but rear door contact is not connected, set rear door output fault");
            }

            // when set rear door to open, but rear door contact is still connected, set rear door output fault
            
            if(is_rear_door_contact_connect() == true
                && (rear_motor.cur_dir == MOTOR_DIRECTION_FORWARD))
            {
                set_rear_motor_output_fault();
                rear_door_stop();
                log_ctrl("when set rear door to open, but rear door contact is still connected, set rear door output fault");
            }

        }
    }
    
}


uint32_t auto_clock_tick_second = 0;    //
uint32_t auto_action_tick = 0;          //

/**
 * @brief This function is used to monitor door auto action.
 *      If front door or rear door is open for 30min, system will close door automatically.
 * 
 * 
 */

void door_auto_action_monitor(void)
{

    auto_action_tick++;

    if (auto_action_tick == 5)     // this is 1s
    {
        auto_action_tick = 0;

        if(work_logic_mode == WORK_LOGIC_MODE_NORMAL
            && is_acd_contact_connect() == true
            && (is_front_door_contact_connect() == false
                || is_rear_door_contact_connect() == false))
        {
            auto_clock_tick_second++;
        }
        else
        {
            auto_clock_tick_second = 0;
        }

        if(auto_clock_tick_second == AUTO_CLOSE_TIME)        
        {
            work_logic_mode = WORK_LOGIC_MODE_INIT;
            auto_clock_tick_second = 0;
        }

        // printf("[DAM] auto close tick %d\r\n", auto_clock_tick_second);
    }
}

/**
 * @brief This function is used to monitor wait ready mode timeout.
 * 
 */

uint32_t wait_ready_mode_timeout_tick = 0;
uint32_t wait_ready_mode_timeout_tick_second = 0;

void wait_ready_mode_timeout_tick_clear(void)
{
    wait_ready_mode_timeout_tick = 0;
    wait_ready_mode_timeout_tick_second = 0;
}

void wait_ready_mode_timeout_monitor(void)      // 不会被调用
{
    if(work_logic_mode == WORK_LOGIC_MODE_WAIT_READY)
    {
        wait_ready_mode_timeout_tick++;
        if(wait_ready_mode_timeout_tick == 25)
        {
            wait_ready_mode_timeout_tick = 0;
            wait_ready_mode_timeout_tick_second++;
            if(wait_ready_mode_timeout_tick_second == MOTOR_RUN_TIMEOUT)
            {
                
                wait_ready_mode_timeout_tick_second = 0;
                log_ctrl("work_logic_mode wait ready 15s finish");

                if(is_acd_contact_connect() == true)
                {
                    if(is_front_door_contact_connect() == true
                        && is_rear_door_contact_connect() == true)
                        {

                        }
                        else
                        {
                            work_logic_mode = WORK_LOGIC_MODE_INIT_FAIL;
                        }
                }
                else
                {
                    if(is_front_door_contact_connect() == false
                        && is_rear_door_contact_connect() == false)
                        {

                        }
                        else
                        {
                            work_logic_mode = WORK_LOGIC_MODE_INIT_FAIL;
                        }
                }
            }
        }
    }
}


uint32_t init_fail_retry_time = 0;
uint32_t tick = 0;
uint32_t init_fail_retry_delay_time = 10;

/**
 * @brief This function is used to control door open and close.
 * 
 */

// void main_ctrl_logic(void)
// {
//     uint32_t i = 0;

//     if(work_logic_mode == WORK_LOGIC_MODE_INIT)
//     {
//         log_ctrl("Init Mode");
//         log_ctrl("work_logic_mode init");

//         if(is_acd_contact_connect() == true)
//         {
//             log_ctrl("air conditioner contactor is connected");

//             front_door_close();
//             rear_door_close();
            
//             if((is_front_door_contact_connect() == true) && (is_rear_door_contact_connect() == true))
//             {
//                 log_ctrl("front door and rear door is closed");
//                 work_logic_mode = WORK_LOGIC_MODE_NORMAL;
//                 log_ctrl("work_logic_mode init to normal");
//             }
//             else
//             {
//                 if(is_front_door_contact_connect() == false)
//                 {
//                     log_ctrl("front door contact is not connected");
//                     log_ctrl("front door close");
//                 }

//                 if(is_rear_door_contact_connect() == false)
//                 {
//                     log_ctrl("rear door contact is not connected");
//                     log_ctrl("rear door close");
//                 }

//                 work_logic_mode = WORK_LOGIC_MODE_WAIT_READY;
//             }

            
//         }
//         else
//         {
//             log_ctrl("air conditioner contactor is not connected");
            

//             front_door_open();
//             rear_door_open();

//             if((is_front_door_contact_connect() == false) && (is_rear_door_contact_connect() == false))
//             {
//                 log_ctrl("front door and rear door is open");
//                 work_logic_mode = WORK_LOGIC_MODE_NORMAL;
//                 log_ctrl("work_logic_mode init to normal");
//             }
//             else
//             {
//                 if(is_front_door_contact_connect() == true)
//                 {
//                     log_ctrl("front door contact is connected");
//                     log_ctrl("front door open");
//                 }

//                 if(is_rear_door_contact_connect() == true)
//                 {
//                     log_ctrl("rear door contact is connected");
//                     log_ctrl("rear door open");
//                 }

//                 work_logic_mode = WORK_LOGIC_MODE_WAIT_READY;
//             }
//         }

       

//     }

//     if(work_logic_mode == WORK_LOGIC_MODE_WAIT_READY)
//     {

//         if(is_acd_contact_connect() == true)
//         {
//             if(is_front_door_contact_connect() == true
//                 && is_rear_door_contact_connect() == true)
//                 {
//                     log_ctrl("front door and rear door is closed");
//                     work_logic_mode = WORK_LOGIC_MODE_NORMAL;
//                     log_ctrl("work_logic_mode to normal");

//                     wait_ready_mode_timeout_tick_clear();
//                 }
//         }
//         else
//         {
//             if(is_front_door_contact_connect() == false
//                 && is_rear_door_contact_connect() == false)
//                 {
//                     log_ctrl("front door and rear door is open");
//                     work_logic_mode = WORK_LOGIC_MODE_NORMAL;
//                     log_ctrl("work_logic_mode to normal");

//                     wait_ready_mode_timeout_tick_clear();
//                 }
//         }
//     }

//     if(work_logic_mode == WORK_LOGIC_MODE_INIT_FAIL)
//     {
//         log_ctrl("Init Fail Mode");
//         init_fail_retry_time++;
//         if(init_fail_retry_time == 3)
//         {
//             log_ctrl("init fail retry 3 times, enter normal mode");
//             fault_out_set(1);
//             work_logic_mode = WORK_LOGIC_MODE_ERROR;

//         }
//         else
//         {
//             log_ctrl("init fail, retry");
            
//             for(i = 0; i < init_fail_retry_delay_time; i++)
//             {
//                 osDelay(1000);
//             }
//             work_logic_mode = WORK_LOGIC_MODE_INIT;
//         }
        
//     }

//     if(work_logic_mode == WORK_LOGIC_MODE_NORMAL)
//     {
//         log_ctrl("[Normal Mode]");
//         if(is_acd_contact_connect() == true)
//         {
//             if(is_front_key_interface_change() == true)
//             {
//                 if(is_front_door_oc_lock() == true)
//                 {
//                     front_door_oc_unlock();
//                     fault_out_set(0);
//                     if(get_front_motor_unlock_dir() == MOTOR_DIRECTION_FORWARD)
//                     {
//                         front_door_open();
//                     }
//                     else if(get_front_motor_unlock_dir() == MOTOR_DIRECTION_REVERSE)
//                     {
//                         front_door_close();
//                     }

//                 }
//                 else
//                 {
//                     if((is_front_door_contact_connect() == true)
//                         || (get_front_motor_cur_dir() == MOTOR_DIRECTION_REVERSE))
//                     {
//                         front_door_open();
//                     }
//                     else
//                     {
//                         front_door_close();
//                     }
//                 }
//             }

//             if(is_rear_key_interface_change() == true)
//             {
//                 if(is_rear_door_oc_lock() == true)
//                 {
//                     rear_door_oc_unlock();
//                     fault_out_set(0);
//                     if(get_rear_motor_unlock_dir() == MOTOR_DIRECTION_FORWARD)
//                     {
//                         rear_door_open();
//                     }
//                     else if(get_rear_motor_unlock_dir() == MOTOR_DIRECTION_REVERSE)
//                     {
//                         rear_door_close();
//                     }

//                 }
//                 else
//                 {
//                     if((is_rear_door_contact_connect() == true)
//                         || (get_rear_motor_cur_dir() == MOTOR_DIRECTION_REVERSE))
//                     {
//                         rear_door_open();
//                     }
//                     else
//                     {
//                         rear_door_close();
//                     }
//                 }
//             }
//         }
//         else
//         {
//             log_ctrl("air conditioner contactor is not connected");
//             work_logic_mode = WORK_LOGIC_MODE_INIT;
//         }
//     }
// }


void main_ctrl_logic(void)
{

    uint32_t i = 0;
    
    if(work_logic_mode == WORK_LOGIC_MODE_INIT)
    {

        fcn_led1_set(1);

        for(i = 0; i < 3; i++)      // 开机时尝试3次动作，判断是否推杆电机是否堵转
        {
            // 尝试触发堵转保护
            if(is_acd_contact_connect() == true)
            {
                front_door_close();
                rear_door_close();
            }
            else
            {
                front_door_open();
                rear_door_open();
            }
        }

        // 启动正常，进入正常模式

        fcn_led1_set(0);    

        work_logic_mode = WORK_LOGIC_MODE_NORMAL;
    }

    if(work_logic_mode == WORK_LOGIC_MODE_NORMAL)
    {

        // 正常状态下，一直处于一下动作循环

        if(is_acd_contact_connect() == false)       // 如果空调接触器断开，并进入空调断开模式
        {
            front_door_open();
            rear_door_open();

            work_logic_mode = WORK_LOGIC_AIRC_DISCONN;
        }  
        else        // 如空调接触器闭合，相应按键反转动作
        {
            if(is_front_key_interface_change() == true)     // 如果前门按键接口有变化
            {
                if(is_front_door_oc_lock() == true)         // 如果前门处于过载保护状态
                {
                    front_door_oc_unlock();     // 解除前门过载保护状态
                    fault_out_set(0);           // 解除故障输出状态
                    if(get_front_motor_unlock_dir() == MOTOR_DIRECTION_FORWARD)     // 按堵转前的反转方向解锁
                    {
                        front_door_open();
                    }
                    else if(get_front_motor_unlock_dir() == MOTOR_DIRECTION_REVERSE)
                    {
                        front_door_close();
                    }

                }
                else
                {
                    if(get_front_motor_cur_dir() == MOTOR_DIRECTION_FORWARD)       // 如没有堵转保持逻辑方向动作
                    {
                        front_door_close();
                    }
                    else if(get_front_motor_cur_dir() == MOTOR_DIRECTION_REVERSE)
                    {
                        front_door_open();
                    }
                }
            }


            // 后门控制逻辑同上

            if(is_rear_key_interface_change() == true)
            {
                if(is_rear_door_oc_lock() == true)
                {
                    rear_door_oc_unlock();
                    fault_out_set(0);
                    if(get_rear_motor_unlock_dir() == MOTOR_DIRECTION_FORWARD)
                    {
                        rear_door_open();
                    }
                    else if(get_rear_motor_unlock_dir() == MOTOR_DIRECTION_REVERSE)
                    {
                        rear_door_close();
                    }

                }
                else
                {
                    if(get_rear_motor_cur_dir() == MOTOR_DIRECTION_FORWARD)
                    {
                        rear_door_close();
                    }
                    else if(get_rear_motor_cur_dir() == MOTOR_DIRECTION_REVERSE)
                    {
                        rear_door_open();
                    }
                }
            }
        }
    }

    if(work_logic_mode == WORK_LOGIC_AIRC_DISCONN)  // 空调接触器断开后，处于这个状态循环
    {
        if(is_acd_contact_connect() == true)        // 一直等待空调接触器闭合
        {
            // 空调接触器闭合后，前后门都关闭
            front_door_close();
            rear_door_close();
            // 退出到正常模式
            work_logic_mode = WORK_LOGIC_MODE_NORMAL;
        }
    }

    if(work_logic_mode == WORK_LOGIC_MODE_INIT_FAIL)    // 空调接触器断开后，开门过程中进入过载保护状态进入这个模式
    {
        log_ctrl("Init Fail Mode");
        init_fail_retry_time++;         // 记录重试次数,注意该值在程序生命期内永远不会清零
        if(init_fail_retry_time == 3)   // 重试3次后，进入错误模式
        {
            log_ctrl("init fail retry 3 times, enter normal mode");
            fault_out_set(1);
            work_logic_mode = WORK_LOGIC_MODE_ERROR;

        }
        else
        {
            log_ctrl("init fail, retry");
            
            for(i = 0; i < init_fail_retry_delay_time; i++)     // 等待一定时间
            {
                osDelay(1000);
            }
            work_logic_mode = WORK_LOGIC_MODE_INIT;     // 进入初始化模式
        }
        
    }
}