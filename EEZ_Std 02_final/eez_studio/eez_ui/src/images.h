#ifndef EEZ_LVGL_UI_IMAGES_H
#define EEZ_LVGL_UI_IMAGES_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const lv_img_dsc_t img_power_0;
extern const lv_img_dsc_t img_power_1;
extern const lv_img_dsc_t img_mode_0;
extern const lv_img_dsc_t img_mode_1;
extern const lv_img_dsc_t img_mode_2;
extern const lv_img_dsc_t img_mode_3;
extern const lv_img_dsc_t img_mode_4;
extern const lv_img_dsc_t img_fan_0;
extern const lv_img_dsc_t img_fan_1;
extern const lv_img_dsc_t img_fan_2;
extern const lv_img_dsc_t img_fan_3;

#ifndef EXT_IMG_DESC_T
#define EXT_IMG_DESC_T
typedef struct _ext_img_desc_t {
    const char *name;
    const lv_img_dsc_t *img_dsc;
} ext_img_desc_t;
#endif

extern const ext_img_desc_t images[11];


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_IMAGES_H*/