/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file fsm_config.h
 * @brief      This is the config file of fsm
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.06, 2017
 * @version    Rehab v1.0.0.0
 */

#ifndef __FSM_CONFIG_H__
#define __FSM_CONFIG_H__

 /**
  * if we can use the devices stand print and input method, like printf, we can define this macro
  */
#define FSM_STD_IN_OUT_ENABLE 1

#ifdef FSM_STD_IN_OUT_ENABLE
#include <stdio.h>
#endif

#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE 
#define FALSE 0
#endif

#endif
