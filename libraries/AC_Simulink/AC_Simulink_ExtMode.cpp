/* Copyright 2025 The MathWorks, Inc. */

#include "AC_Simulink_ExtMode.h"

volatile boolean_T runModel;

AC_Simulink_ExtMode::AC_Simulink_ExtMode() {}

void AC_Simulink_ExtMode::init() {
    runModel = false;
    this->setErrorStatus(0);
    // Parse External Mode command line arguments
    errorCode = extmodeParseArgs(0, (const char**)NULL);
    if (errorCode == EXTMODE_SUCCESS) {
        MW_StringifyDefineFunction(MODEL, _initialize)();
        runModel = this->getErrorStatus();
        myhal.scheduler->thread_create(FUNCTOR_BIND_MEMBER(&AC_Simulink_ExtMode::backgroundthreadExtMode, void), "SL Ext. Mode", 8192, AP_HAL::Scheduler::PRIORITY_IO, -1);
    }
}

void AC_Simulink_ExtMode::update() {
    if (runModel) {
        extmodeSimulationTime_T currentTime = (extmodeSimulationTime_T)0;

        currentTime = (extmodeSimulationTime_T)  MW_StringifyDefineFunction(MODEL, _M)->Timing.taskTime0; 

        MW_StringifyDefineFunction(MODEL, _step)();

        extmodeEvent((extmodeEventId_T)0, currentTime);
        runModel =  !extmodeSimulationComplete() && !extmodeStopRequested()&&
                !rtmGetStopRequested(MW_StringifyDefineFunction(MODEL, _M));        
    } else {
        AC_Simulink_ExtMode::reset();
    }
}

void AC_Simulink_ExtMode::reset() {
    runModel = 0;
    MW_StringifyDefineFunction(MODEL, _terminate)();
}

void AC_Simulink_ExtMode::backgroundthreadExtMode() {
    // External Mode initialization
    errorCode = extmodeInit(MW_StringifyDefineFunction(MODEL, _M)->extModeInfo, &rtmGetTFinal(MW_StringifyDefineFunction(MODEL, _M)));
    if (errorCode == EXTMODE_SUCCESS)
    {
        // Wait until a Start or Stop Request has been received from the Host
        extmodeWaitForHostRequest(EXTMODE_WAIT_FOREVER);
        if (extmodeStopRequested())
        {
            rtmSetStopRequested(MW_StringifyDefineFunction(MODEL, _M), true);
        }
    }
    runModel =  !extmodeSimulationComplete() && !extmodeStopRequested()&&
                !rtmGetStopRequested(MW_StringifyDefineFunction(MODEL, _M));
    while (runModel)
    {
        extmodeBackgroundRun();
    }
    // External Mode reset
    extmodeReset();                                     
}

void AC_Simulink_ExtMode::setErrorStatus(const char_T* status) {
#if defined(rtmSetErrorStatus)
    rtmSetErrorStatus(MW_StringifyDefineFunction(MODEL, _M), status);
#else
    MW_StringifyDefineFunction(MODEL, _M)->setErrorStatus(status);
#endif
}

bool AC_Simulink_ExtMode::getErrorStatus() {
#if defined(rtmGetErrorStatus)
    return rtmGetErrorStatus(MW_StringifyDefineFunction(MODEL, _M)) == (NULL);
#else
    return MW_StringifyDefineFunction(MODEL, _M)->getErrorStatus() == (NULL);
#endif
}