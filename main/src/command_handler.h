#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include <Arduino.h>
#include "../lib/Command/Command.h"
#include "motor_control.h"
#include "lqr_controller.h"

class CommandHandler {
public:
    CommandHandler();
    void init();
    void processCommand(char* cmd);

private:
    // Command callbacks
    static void doTA(char* cmd);
    static void doSV(char* cmd);
    static void doSA(char* cmd);
    static void doSTART(char* cmd);
    static void doMOTOR(char* cmd);
    static void doTVQ(char* cmd);
    static void doTVV(char* cmd);
    static void doVV(char* cmd);
    static void doVQ(char* cmd);
    static void doVP1(char* cmd);
    static void doVI1(char* cmd);
    static void doVP2(char* cmd);
    static void doVI2(char* cmd);
    static void doTV(char* cmd);
    static void doK31(char* cmd);
    static void doK32(char* cmd);
    static void doK33(char* cmd);
    static void doK41(char* cmd);
    static void doK42(char* cmd);
    static void doK43(char* cmd);

    Command comm;
};

extern CommandHandler commandHandler;
extern bool motor_enable_flag;
extern int test_flag;
extern float target_velocity;
extern float target_voltage;

#endif // COMMAND_HANDLER_H
