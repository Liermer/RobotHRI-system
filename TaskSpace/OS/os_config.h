/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file os_config.h
 * @brief      This is the config file of os
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Nov.22, 2017
 * @version    Rehab v1.0.0.0
 */
#ifndef __OS_CONFIG_H__
#define __OS_CONFIG_H__

 /**
  * if we can use the devices stand print and input method, like printf, we can define this macro
  */
//#define OS_STD_IN_OUT_ENABLE

#ifdef OS_STD_IN_OUT_ENABLE
#include <stdio.h>
#endif

#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE 
#define FALSE 0
#endif

#endif
