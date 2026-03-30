#include "app_chassis.h"

#include "cmsis_os.h"

#define KP 150.0f
#define KI 0.75f
#define I_OUT_MAX 5000.0f
#define I_VARIABLE 100.0f


void Chassis_t::motorInit() {
	DjiMotorInitConfig_s lf={
		.topic_name = (char*)"lf_motor",
		.type = M3508,
		.control_mode = DJI_VELOCITY,
		.can_config = {
			.can_number = 1,
			.tx_id = 0x200,
			.rx_id = 0x201,
		},
		.reduction_ratio = 19.0f,
		.velocity_pid_config = {
			.kp = KP,
			.ki = KI,
			.i_max = I_OUT_MAX,
			.out_max = 16384.0f,
			.i_variable_min = I_VARIABLE,
		},
	};
	motor_lf = Motor_Dji_Register(&lf);

	DjiMotorInitConfig_s rf={
		.topic_name = (char*)"rf_motor",
		.type = M3508,
		.control_mode = DJI_VELOCITY,
		.can_config = {
			.can_number = 1,
			.tx_id = 0x200,
			.rx_id = 0x202,
		},
		.reduction_ratio = 19.0f,
		.velocity_pid_config = {
			.kp = KP,
			.ki = KI,
			.i_max = I_OUT_MAX,
			.out_max = 16384.0f,
			.i_variable_min = I_VARIABLE,
		},
	};
	motor_rf = Motor_Dji_Register(&rf);

	DjiMotorInitConfig_s lb={
		.topic_name = (char*)"lb_motor",
		.type = M3508,
		.control_mode = DJI_VELOCITY,
		.can_config = {
			.can_number = 1,
			.tx_id = 0x200,
			.rx_id = 0x203,
		},
		.reduction_ratio = 19.0f,
		.velocity_pid_config = {
			.kp = KP,
			.ki = KI,
			.i_max = I_OUT_MAX,
			.out_max = 16384.0f,
			.i_variable_min = I_VARIABLE,
		},
	};
	motor_lb = Motor_Dji_Register(&lb);

	DjiMotorInitConfig_s rb={
		.topic_name = (char*)"rb_motor",
		.type = M3508,
		.control_mode = DJI_VELOCITY,
		.can_config = {
			.can_number = 1,
			.tx_id = 0x200,
			.rx_id = 0x204,
		},
		.reduction_ratio = 19.0f,
		.velocity_pid_config = {
			.kp = KP,
			.ki = KI,
			.i_max = I_OUT_MAX,
			.out_max = 16384.0f,
			.i_variable_min = I_VARIABLE,
		},
	};
	motor_rb = Motor_Dji_Register(&rb);

	while (!(motor_lf && motor_rf && motor_lb && motor_rb)) {	// 检查是否注册完成
		osDelay(1);
	}
}

void Chassis_t::init() {
	motorInit();	// 初始化底盘电机
	R=0.0765f;			// 轮子半径，单位为米
	L=0.23f;			// 轮子到机器人中心的距离，单位为米
	t=0.0f;			// 变速小陀螺的时间变量初始化
}

void Chassis_t::inverseKinematics() {
	// 计算每个轮子线速度
	float v_lf = (target_vx - target_vy) * COS_PI_4 + target_vw * L;
	float v_rf = (-target_vx - target_vy) * COS_PI_4 + target_vw * L;
	float v_lb = (-target_vx + target_vy) * COS_PI_4 + target_vw * L;
	float v_rb = (target_vx + target_vy) * COS_PI_4 + target_vw * L;

	// 将线速度转换为轮子转速（rpm）
	target_rpm_lf = v_lf / R / RPM_TO_RAD_RATIO;
	target_rpm_rf = v_rf / R / RPM_TO_RAD_RATIO;
	target_rpm_lb = v_lb / R / RPM_TO_RAD_RATIO;
	target_rpm_rb = v_rb / R / RPM_TO_RAD_RATIO;
}

void Chassis_t::forwardKinematics() {
	float *w_lf,*w_rf,*w_lb,*w_rb;
	w_lf = &motor_lf->message.out_velocity;
	w_rf = &motor_rf->message.out_velocity;
	w_lb = &motor_lb->message.out_velocity;
	w_rb = &motor_rb->message.out_velocity;

	// 将轮子转速转换为线速度
	float v_lf = *w_lf * R * RPM_TO_RAD_RATIO;
	float v_rf = *w_rf * R * RPM_TO_RAD_RATIO;
	float v_lb = *w_lb * R * RPM_TO_RAD_RATIO;
	float v_rb = *w_rb * R * RPM_TO_RAD_RATIO;

	// 计算机器人线速度和角速度
	now_vx = (v_lf - v_rf - v_lb + v_rb) / COS_PI_4 / 4.0f;
	now_vy = (-v_lf - v_rf + v_lb + v_rb) / COS_PI_4 / 4.0f;
	now_vw = (v_lf + v_rf + v_lb + v_rb) / (4.0f * L);
}

void Chassis_t::motorControl() {
	Pid_Enable(motor_lf->velocity_pid);
	Pid_Enable(motor_rf->velocity_pid);
	Pid_Enable(motor_lb->velocity_pid);
	Pid_Enable(motor_rb->velocity_pid);
	Motor_Dji_Control(motor_lf, target_rpm_lf);
	Motor_Dji_Control(motor_rf, target_rpm_rf);
	Motor_Dji_Control(motor_lb, target_rpm_lb);
	Motor_Dji_Control(motor_rb, target_rpm_rb);
}

void Chassis_t::motorDisable() {
	Pid_Disable(motor_lb->velocity_pid);
	Pid_Disable(motor_rf->velocity_pid);
	Pid_Disable(motor_lb->velocity_pid);
	Pid_Disable(motor_rb->velocity_pid);
	motor_lf->output = 0.0f;
	motor_rf->output = 0.0f;
	motor_lb->output = 0.0f;
	motor_rb->output = 0.0f;
}

