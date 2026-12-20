/**
 * @file main.cpp
 *
 * LVGL PC simulator.
 */

#include "lvgl/lvgl.h"
#include "hal.h"
#include "label.h"
#include "button.h"
#include <cstdio>
#include <string>

/* The LVGL Editor writes the UI's resolution into lv_conf.h */
#ifndef UI_HOR_RES
#define UI_HOR_RES 800
#endif
#ifndef UI_VER_RES
#define UI_VER_RES 480
#endif

#include <unistd.h>
static void msleep(uint32_t ms) { usleep(ms * 1000); }

// The label to update is passed as the callback's user data.
static void count_clicks_cb(lv_event_t * e)
{
    static int clicks = 0;
    UI::Label label(UI::Wrap{}, static_cast<lv_obj_t *>(lv_event_get_user_data(e)));
    label.SetText("Clicks: " + std::to_string(++clicks));
}

int main(void)
{
    lv_init();

    hal_init(UI_HOR_RES, UI_VER_RES);

    auto screen = UI::ActiveScreen().SetBgColor(0x003a57);

    auto label = UI::Label(screen.get())
    .Align(LV_ALIGN_CENTER)
    .SetTextColor(0xff0000)
    .SetTextFont(&lv_font_montserrat_24)
    .SetText("Hello, LVGL!");

    UI::Button(screen.get())
    .SetText("Click me!")
    .SetTextColor(0x00ff00)
    .SetSize(100, 50)
    .Align(LV_ALIGN_BOTTOM_MID)
    .AddEventCb([label, i = 0](lv_event_t*) mutable {
        printf("Button clicked!\n");
        i = (i + 1) % LV_PALETTE_LAST;
        label.SetTextColor(lv_palette_main(static_cast<lv_palette_t>(i)));
    });

    UI::Button(screen.get())
    .SetText("Click me too!")
    .SetTextColor(0x000000)
    .SetSize(100, 100)
    .AddEventCb(count_clicks_cb, LV_EVENT_CLICKED, label.get());

    while(1) {
        uint32_t idle_ms = lv_timer_handler();
        if(idle_ms == LV_NO_TIMER_READY) idle_ms = LV_DEF_REFR_PERIOD;
        msleep(idle_ms);
    }

    return 0;
}
