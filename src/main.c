/**
 * @file main.c
 *
 * LVGL PC simulator. The same UI as main.cpp, written with the plain LVGL C API.
 */

#include "lvgl/lvgl.h"
#include "hal.h"
#include <stdio.h>

/* The LVGL Editor writes the UI's resolution into lv_conf.h */
#ifndef UI_HOR_RES
#define UI_HOR_RES 800
#endif
#ifndef UI_VER_RES
#define UI_VER_RES 480
#endif

#ifdef _WIN32
#include <windows.h>
static void msleep(uint32_t ms) { Sleep(ms); }
#else
#include <unistd.h>
static void msleep(uint32_t ms) { usleep(ms * 1000); }
#endif

/* The label to update is passed as the callback's user data. */
static void change_color_cb(lv_event_t * e)
{
    static int i = 0;
    lv_obj_t * label = lv_event_get_user_data(e);
    printf("Button clicked!\n");
    i = (i + 1) % LV_PALETTE_LAST;
    lv_obj_set_style_text_color(label, lv_palette_main((lv_palette_t)i), 0);
}

/* The label to update is passed as the callback's user data. */
static void count_clicks_cb(lv_event_t * e)
{
    static int clicks = 0;
    lv_obj_t * label = lv_event_get_user_data(e);
    lv_label_set_text_fmt(label, "Clicks: %d", ++clicks);
}

int main(void)
{
    lv_init();

    hal_init(UI_HOR_RES, UI_VER_RES);

    lv_obj_t * screen = lv_screen_active();
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x003a57), 0);

    lv_obj_t * label = lv_label_create(screen);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(label, lv_color_hex(0xff0000), 0);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_24, 0);
    lv_label_set_text(label, "Hello, LVGL!");

    /* A button has no text of its own: it is shown in a centered child label. */
    lv_obj_t * btn = lv_button_create(screen);
    lv_obj_t * btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "Click me!");
    lv_obj_center(btn_label);
    lv_obj_set_style_text_color(btn, lv_color_hex(0x00ff00), 0);
    lv_obj_set_size(btn, 100, 50);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_add_event_cb(btn, change_color_cb, LV_EVENT_CLICKED, label);

    lv_obj_t * btn2 = lv_button_create(screen);
    lv_obj_t * btn2_label = lv_label_create(btn2);
    lv_label_set_text(btn2_label, "Click me too!");
    lv_obj_center(btn2_label);
    lv_obj_set_style_text_color(btn2, lv_color_hex(0x000000), 0);
    lv_obj_set_size(btn2, 100, 100);
    lv_obj_add_event_cb(btn2, count_clicks_cb, LV_EVENT_CLICKED, label);

    while(1) {
        uint32_t idle_ms = lv_timer_handler();
        if(idle_ms == LV_NO_TIMER_READY) idle_ms = LV_DEF_REFR_PERIOD;
        msleep(idle_ms);
    }

    return 0;
}
