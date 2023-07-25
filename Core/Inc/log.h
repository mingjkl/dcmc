/*
 * @Author: emmovo
 * @Date: 2023-07-23 15:18:46
 * @LastEditors: emmovo
 * @LastEditTime: 2023-07-24 20:41:14
 * @FilePath: \firmware\Core\Inc\log.h
 * @Description: 
 * 
 * Copyright (c) 2023 by mingjkl@live.com/emmovo.com, All Rights Reserved. 
 */
#ifndef __LOG_H__
#define __LOG_H__



#include "main.h"

#define CTRL_LOGIC_LOG_ENABLE 0
#define ACTION_LOG_ENABLE 0


void log_ctrl(uint8_t *pData);
void log_action(uint8_t *pData);

#endif // __LOG_H__