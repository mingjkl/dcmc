/*
 * @Author: emmovo
 * @Date: 2023-07-22 13:19:56
 * @LastEditors: emmovo
 * @LastEditTime: 2023-08-24 15:24:06
 * @FilePath: \firmware\Core\Inc\ctrl_logic.h
 * @Description: 
 * 
 * Copyright (c) 2023 by mingjkl@live.com/emmovo.com, All Rights Reserved. 
 */

#ifndef __CTRL_LOGIC_H
#define __CTRL_LOGIC_H


// #define MOTOR_WORKING_TIMEOUT_MS 15000

#define MOTOR_WORKING_TIMEOUT_MS 5000
#define CURRENT_THRESHOLD_MAX 2100
#define CURRENT_THRESHOLD_MIN 500

#define MOTOR_STATUS_DEFAULT {                      \
                            false,                  \
                            MOTOR_DIRECTION_STOP,   \
                            MOTOR_DIRECTION_STOP,   \
                            0,                       \
                            false,                  \
                            false,                  \
                            false,                  \
                            }

enum motor_direction_e
{
    MOTOR_DIRECTION_FORWARD,
    MOTOR_DIRECTION_REVERSE,
    MOTOR_DIRECTION_STOP,
};

// enum work_logic_mode_e
// {
//     WORK_LOGIC_MODE_INIT,     // when power on, system will enter this mode
//     WORK_LOGIC_MODE_NORMAL,   // normal mode, system will enter this mode after init
// };

enum work_logic_mode_e
{
    WORK_LOGIC_MODE_INIT,     // when power on, system will enter this mode
    WORK_LOGIC_MODE_WAIT_READY,
    WORK_LOGIC_MODE_INIT_FAIL,
    WORK_LOGIC_MODE_ERROR,
    WORK_LOGIC_MODE_NORMAL,   // normal mode, system will enter this mode after init
    WORK_LOGIC_AIRC_DISCONN,    // air conditioner disconnect
};

struct motor_status_s
{
    bool is_oc_lock;                        // over current lock flag
    enum motor_direction_e unlock_dir;      // after unlock, motor will run in this direction
    enum motor_direction_e cur_dir;         // current motor direction
    uint32_t work_time_ms;                  // motor working time
    bool is_working;                        // motor is working flag
    bool is_working_timeout;                // motor working timeout flag, if motor working time > MOTOR_WORKING_TIMEOUT_MS, this flag will be set
    bool output_fault;                      // motor output fault flag
};




void motor_cur_monitor(void);
void motor_fault_monitor(void);
void main_ctrl_logic(void);
void door_auto_action_monitor(void);
void wait_ready_mode_timeout_monitor(void);
bool is_all_door_close(void);
#endif