#ifndef __DEVICE_LOST_STATE_H__
#define __DEVICE_LOST_STATE_H__

extern FSMState g_device_lost_state;

void initialDeviceLostState(void);
void intoDeviceLostState(void);
void exitDeviceLostState(void);
unsigned int checkConditonOfDeviceLostState(void);
void runDeviceLostState(void);

#endif
