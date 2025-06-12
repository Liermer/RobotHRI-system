#ifndef __TASK_MANAGER_H__
#define __TASK_MANAGER_H__

typedef enum TASK_ID_
{
	TSK_ID_NONE = 0,
	TSK_ID_FSM
}TSK_ID;

typedef enum TASK_PRIORITY_LEVEL_
{
	TSK_PRI_0 = 0,  // kept by os,  user can not used
	TSK_PRI_1,
	TSK_PRI_2,
	TSK_PRI_3,
	TSK_PRI_4,
	TSK_PRI_5,
	TSK_PRI_6,
	TSK_PRI_7,
	TSK_PRI_8,
	TSK_PRI_9,
	TSK_PRI_10,
	TSK_PRI_11,
	TSK_PRI_12,
	TSK_PRI_13,
	TSK_PRI_14,
	TSK_PRI_15,
	TSK_PRI_16,
	TSK_PRI_17,
	TSK_PRI_18,
	TSK_PRI_19,
	TSK_PRI_20
}TASK_PRIORITY_LEVEL;

void initialTaskManager(void);

#endif
