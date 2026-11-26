#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _objects_t {
    lv_obj_t *thermostat;
    lv_obj_t *onoff_button_1;
    lv_obj_t *mode_button_1;
    lv_obj_t *fan_button_1;
    lv_obj_t *obj0;
    lv_obj_t *obj1;
    lv_obj_t *obj2;
    lv_obj_t *th_container;
    lv_obj_t *mode;
    lv_obj_t *fan;
    lv_obj_t *obj3;
    lv_obj_t *obj4;
    lv_obj_t *obj5;
    lv_obj_t *obj6;
    lv_obj_t *obj7;
} objects_t;

extern objects_t objects;

enum ScreensEnum {
    SCREEN_ID_THERMOSTAT = 1,
};

void create_screen_thermostat();
void tick_screen_thermostat();

void create_screens();
void tick_screen(int screen_index);


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/