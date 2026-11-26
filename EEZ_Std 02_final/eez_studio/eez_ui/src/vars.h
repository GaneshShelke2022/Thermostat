#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations



// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_SWITCH_STATE = 0,
    FLOW_GLOBAL_VARIABLE_SET_TEMP = 1,
    FLOW_GLOBAL_VARIABLE_ACT_TEMP = 2,
    FLOW_GLOBAL_VARIABLE_MODE = 3,
    FLOW_GLOBAL_VARIABLE_FAN_MODE = 4
};

// Native global variables



#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/