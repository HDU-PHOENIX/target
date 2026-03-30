#ifndef __APP_CHASSIS_H__
#define __APP_CHASSIS_H__

#include "main.h"
#include "dev_motor_dji.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RPM_TO_RAD_RATIO static_cast<float>(2.0 * M_PI / 60.0)
#define COS_PI_4 static_cast<float>(std::cos(M_PI / 4.0f))

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

class Chassis_t {
public:
    Chassis_t() = default;
    ~Chassis_t() = default;

    DjiMotorInstance_s* motor_lf;   // 左前
    DjiMotorInstance_s* motor_rf;   // 右前
    DjiMotorInstance_s* motor_lb;   // 左后
    DjiMotorInstance_s* motor_rb;   // 右后

    float target_vx;
    float target_vy;
    float target_vw;

    float target_rpm_lf;
    float target_rpm_rf;
    float target_rpm_lb;
    float target_rpm_rb;

    float now_vx;
    float now_vy;
    float now_vw;

    float R;
    float L;

    float t; // 给变速小陀螺的时间变量

    void init();
    void forwardKinematics();  // 正运动学
    void inverseKinematics();  // 逆运动学
    void motorControl();
    void motorDisable();

private:
    void motorInit();


};

#endif /* __cplusplus */

#endif /* __APP_CHASSIS_H__ */
