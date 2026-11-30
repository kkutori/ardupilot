/* Copyright 2025 The MathWorks, Inc. */

#pragma once

/// @file    AC_Simulink_ExtMode.h
/// @brief   External mode implementation of Simulink integration

#include "AC_Simulink_Base.h"
#include "AC_Simulink_ModelDefines.h"
#include <AP_HAL/AP_HAL.h>
#include "xcp.h"
#include "ext_mode.h"

class AC_Simulink_ExtMode : public AC_Simulink_Base {
public:
    AC_Simulink_ExtMode();
    ~AC_Simulink_ExtMode() override {}

    void init() override;
    void update() override;
    void reset() override;

    void setErrorStatus(const char_T* status);
    bool getErrorStatus();    

    CLASS_NO_COPY(AC_Simulink_ExtMode);

protected:
#ifdef EXT_MODE
    extmodeErrorCode_T errorCode = EXTMODE_SUCCESS;
#endif    
    const AP_HAL::HAL &myhal = AP_HAL::get_HAL();

private:
    void backgroundthreadExtMode();
};