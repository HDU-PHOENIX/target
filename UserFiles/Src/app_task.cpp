#include "app_task.h"

Chassis_t chassis;
RobotState_s robot_state;
Dr16Instance_s *remote;
Hc05_t hc05;

float test_kp, test_ki, test_i_max, test_i_min;
void debugTask(void const * argument) {
    for (;;) {
        // chassis.motor_lf->velocity_pid->kp = test_kp;
        // chassis.motor_lf->velocity_pid->ki = test_ki;
        // chassis.motor_lf->velocity_pid->i_max = test_i_max;
        // chassis.motor_lf->velocity_pid->i_variable_min = test_i_min;
        // chassis.motor_rf->velocity_pid->kp = test_kp;
        // chassis.motor_rf->velocity_pid->ki = test_ki;
        // chassis.motor_rf->velocity_pid->i_max = test_i_max;
        // chassis.motor_rf->velocity_pid->i_variable_min = test_i_min;
        // chassis.motor_lb->velocity_pid->kp = test_kp;
        // chassis.motor_lb->velocity_pid->ki = test_ki;
        // chassis.motor_lb->velocity_pid->i_max = test_i_max;
        // chassis.motor_lb->velocity_pid->i_variable_min = test_i_min;
        // chassis.motor_rb->velocity_pid->kp = test_kp;
        // chassis.motor_rb->velocity_pid->ki = test_ki;
        // chassis.motor_rb->velocity_pid->i_max = test_i_max;
        // chassis.motor_rb->velocity_pid->i_variable_min = test_i_min;
        osDelay(10);
    }
}

void chassisTask(void const * argument) {
    chassis.init();
    for (;;) {
        switch (robot_state.move_state) {
            case ROBOT_MOVE_DISABLE:
                chassis.target_vx = chassis.target_vy = 0.0f;
                break;
            case ROBOT_MOVE_CHANGE:
                chassis.target_vx = static_cast<float>(remote->dr16_handle.ch3) / 660.0f * 5.0f;
                chassis.target_vy = -static_cast<float>(remote->dr16_handle.ch2) / 660.0f * 5.0f;
                if (robot_state.gyros_state == ROBOT_GYROS_DISABLE) {
                    chassis.target_vw = static_cast<float>(remote->dr16_handle.ch0) / 660.0f * static_cast<float>(M_PI);
                }
                break;
            case ROBOT_MOVE_CONSTANT:
                chassis.target_vx = 0.0f;
                if ((remote->dr16_handle.ch2) < -600) {
                    chassis.target_vy = 2.5f;
                } else if ((remote->dr16_handle.ch2) > 600) {
                    chassis.target_vy = -2.5f;
                } else {
                    chassis.target_vy = 0.0f;
                }
                break;
            default:
                chassis.target_vx = chassis.target_vy = 0.0f;
                break;
        }
        switch (robot_state.gyros_state) {
            case ROBOT_GYROS_DISABLE:
                break;
            case ROBOT_GYROS_CONSTANT:
                chassis.target_vx=chassis.target_vy=0.0f;
                chassis.target_vw = static_cast<float>(M_PI) * 4.0f;
                break;
            case ROBOT_GYROS_CHANGE:
                chassis.target_vx=chassis.target_vy=0.0f;
                chassis.target_vw = static_cast<float>(M_PI) * 4.0f + 1.0f * static_cast<float>(M_PI) * sin(chassis.t);
                chassis.t += 0.005f;
                if (chassis.t > 2.0f * M_PI) {
                    chassis.t -= 2.0f * M_PI;
                }
                break;
        }
        chassis.inverseKinematics();
        osDelay(1);
    }
}

void motorControlTask(void const * argument) {
    remote = Dr16_Register(&huart1);
    for (;;) {
        switch (remote->dr16_handle.s1) {
        case 1:
            robot_state.move_state = ROBOT_MOVE_DISABLE;
            break;
        case 3:
            robot_state.move_state = ROBOT_MOVE_CHANGE;
            break;
        case 2:
            robot_state.move_state = ROBOT_MOVE_CONSTANT;
            break;
        default:
            robot_state.move_state = ROBOT_MOVE_DISABLE;
            break;
        }
        switch (remote->dr16_handle.s2) {
        case 1:
            robot_state.gyros_state = ROBOT_GYROS_DISABLE;
            break;
        case 3:
            robot_state.gyros_state = ROBOT_GYROS_CONSTANT;
            break;
        case 2:
            robot_state.gyros_state = ROBOT_GYROS_CHANGE;
            break;
        default:
            robot_state.gyros_state = ROBOT_GYROS_DISABLE;
            break;
        }

        if (robot_state.gyros_state == ROBOT_GYROS_DISABLE
            && robot_state.move_state == ROBOT_MOVE_DISABLE) {
            chassis.motorDisable();
        } else {
            chassis.motorControl();
        }
        Motor_Dji_Transmit(chassis.motor_lf);
        osDelay(1);
    }
}

osSemaphoreId bluetoothSemHandle;
osSemaphoreDef(bluetoothSem);

void bluetoothTask(void const* argument) {
    hc05Init(&hc05);
    bluetoothSemHandle = osSemaphoreCreate(osSemaphore(bluetoothSem), 1);
    osSemaphoreWait(bluetoothSemHandle, 0);
    hc05Transmit(&hc05, chassis.now_vx, chassis.now_vy, chassis.now_vw);
    for (;;) {
        if (osSemaphoreWait(bluetoothSemHandle, osWaitForever) == osOK) {
            chassis.forwardKinematics();
            hc05Transmit(&hc05, chassis.now_vx, chassis.now_vy, chassis.now_vw);
        }
    }
}

