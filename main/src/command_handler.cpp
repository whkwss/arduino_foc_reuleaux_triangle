#include "command_handler.h"
#include "wifi_comm.h"
#include <Preferences.h>

extern Preferences preferences;

CommandHandler commandHandler;
bool motor_enable_flag = false;
int test_flag = 0;
float target_velocity = 0;
float target_voltage = 0;

CommandHandler::CommandHandler() {
}

void CommandHandler::init() {
    comm.add("TA", doTA);
    comm.add("START", doSTART);
    comm.add("MOTOR", doMOTOR);
    comm.add("SV", doSV);
    comm.add("SA", doSA);
    comm.add("TVQ", doTVQ);
    comm.add("TVV", doTVV);
    comm.add("VV", doVV);
    comm.add("VQ", doVQ);
    comm.add("VP1", doVP1);
    comm.add("VI1", doVI1);
    comm.add("VP2", doVP2);
    comm.add("VI2", doVI2);
    comm.add("TV", doTV);
    comm.add("K31", doK31);
    comm.add("K32", doK32);
    comm.add("K33", doK33);
    comm.add("K41", doK41);
    comm.add("K42", doK42);
    comm.add("K43", doK43);
}

void CommandHandler::processCommand(char* cmd) {
    comm.run(cmd);
}

// Command callbacks
void CommandHandler::doTA(char* cmd) {
    commandHandler.comm.scalar(&lqrController.target_angle, cmd);
    preferences.putFloat("target_angle", lqrController.target_angle);
    LOG_INFOF("Target angle set to: %.2f", lqrController.target_angle);
}

void CommandHandler::doSV(char* cmd) {
    commandHandler.comm.scalar(&lqrController.swing_up_voltage, cmd);
    preferences.putFloat("swing_voltage", lqrController.swing_up_voltage);
    LOG_INFOF("Swing voltage set to: %.2f", lqrController.swing_up_voltage);
}

void CommandHandler::doSA(char* cmd) {
    commandHandler.comm.scalar(&lqrController.swing_up_angle, cmd);
    preferences.putFloat("swing_angle", lqrController.swing_up_angle);
    LOG_INFOF("Swing angle set to: %.2f", lqrController.swing_up_angle);
}

void CommandHandler::doSTART(char* cmd) {
    bool flag = wifiComm.getDataFlag();
    wifiComm.setDataFlag(!flag);
}

void CommandHandler::doMOTOR(char* cmd) {
    if (motor_enable_flag)
        motorControl.enable();
    else
        motorControl.disable();
    motor_enable_flag = !motor_enable_flag;
}

void CommandHandler::doTVQ(char* cmd) {
    if (test_flag == 1)
        test_flag = 0;
    else {
        motorControl.setControlMode(MotionControlType::torque);
        test_flag = 1;
    }
}

void CommandHandler::doTVV(char* cmd) {
    if (test_flag == 2)
        test_flag = 0;
    else {
        motorControl.setControlMode(MotionControlType::velocity);
        test_flag = 2;
    }
}

void CommandHandler::doVV(char* cmd) {
    commandHandler.comm.scalar(&target_velocity, cmd);
}

void CommandHandler::doVQ(char* cmd) {
    commandHandler.comm.scalar(&target_voltage, cmd);
}

void CommandHandler::doVP1(char* cmd) {
    commandHandler.comm.scalar(&lqrController.v_p_1, cmd);
    preferences.putFloat("vp1", lqrController.v_p_1);
    LOG_DEBUGF("VP1 set to: %.3f", lqrController.v_p_1);
}

void CommandHandler::doVI1(char* cmd) {
    commandHandler.comm.scalar(&lqrController.v_i_1, cmd);
    preferences.putFloat("vi1", lqrController.v_i_1);
    LOG_DEBUGF("VI1 set to: %.3f", lqrController.v_i_1);
}

void CommandHandler::doVP2(char* cmd) {
    commandHandler.comm.scalar(&lqrController.v_p_2, cmd);
    preferences.putFloat("vp2", lqrController.v_p_2);
    LOG_DEBUGF("VP2 set to: %.3f", lqrController.v_p_2);
}

void CommandHandler::doVI2(char* cmd) {
    commandHandler.comm.scalar(&lqrController.v_i_2, cmd);
    preferences.putFloat("vi2", lqrController.v_i_2);
    LOG_DEBUGF("VI2 set to: %.3f", lqrController.v_i_2);
}

void CommandHandler::doTV(char* cmd) {
    commandHandler.comm.scalar(&target_velocity, cmd);
}

void CommandHandler::doK31(char* cmd) {
    commandHandler.comm.scalar(&lqrController.LQR_K3_1, cmd);
}

void CommandHandler::doK32(char* cmd) {
    commandHandler.comm.scalar(&lqrController.LQR_K3_2, cmd);
}

void CommandHandler::doK33(char* cmd) {
    commandHandler.comm.scalar(&lqrController.LQR_K3_3, cmd);
}

void CommandHandler::doK41(char* cmd) {
    commandHandler.comm.scalar(&lqrController.LQR_K4_1, cmd);
}

void CommandHandler::doK42(char* cmd) {
    commandHandler.comm.scalar(&lqrController.LQR_K4_2, cmd);
}

void CommandHandler::doK43(char* cmd) {
    commandHandler.comm.scalar(&lqrController.LQR_K4_3, cmd);
}
