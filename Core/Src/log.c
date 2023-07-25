/*
 * @Author: emmovo
 * @Date: 2023-07-23 15:18:33
 * @LastEditors: emmovo
 * @LastEditTime: 2023-07-23 15:33:23
 * @FilePath: \firmware\Core\Src\log.c
 * @Description: 
 * 
 * Copyright (c) 2023 by mingjkl@live.com/emmovo.com, All Rights Reserved. 
 */


#include "log.h"
#include "main.h"




void log_ctrl(uint8_t *pData)
{
#if CTRL_LOGIC_LOG_ENABLE
    printf("[CTL] %s\r\n", pData);
#endif
}

void log_action(uint8_t *pData)
{
#if ACTION_LOG_ENABLE
    printf("[ACT] %s\r\n", pData);
#endif
}
