#ifndef __APP_TASK_H__
#define __APP_TASK_H__

#include "main.h"
#include "cmsis_os.h"
#include "app_chassis.h"

#include "dev_dr16.h"
#include "dev_motor_dji.h"
#include "dev_hc05.h"

typedef enum {
    ROBOT_MOVE_DISABLE = 0,
    ROBOT_MOVE_CHANGE,
    ROBOT_MOVE_CONSTANT,
}RobotMove_e;

typedef enum {
    ROBOT_GYROS_DISABLE = 0,
    ROBOT_GYROS_CONSTANT,
    ROBOT_GYROS_CHANGE,
}RobotGyroscope_e;

typedef struct {
    RobotMove_e move_state;
    RobotGyroscope_e gyros_state;
}RobotState_s;

#ifdef __cplusplus
extern "C" {
#endif

void debugTask(void const* argument);
void chassisTask(void const * argument);
void motorControlTask(void const * argument);
void bluetoothTask(void const * argument);

#ifdef __cplusplus
}
#endif

#endif
