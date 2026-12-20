#pragma once

#include "lvgl/lvgl.h"
#include <concepts>
#include <type_traits>
#include <utility>

namespace UI {

// A color as 0xRRGGBB or as an lv_color_t, e.g. lv_palette_main(LV_PALETTE_BLUE).
struct Color {
    Color(uint32_t hex) : value(lv_color_hex(hex)) {}
    Color(lv_color_t color) : value(color) {}
    lv_color_t value;
};

// A style selector: a part, a state, or both, e.g. {LV_PART_INDICATOR, LV_STATE_PRESSED}.
// Use this instead of `LV_PART_x | LV_STATE_y`: OR-ing the two enum types is
// deprecated since C++20.
struct Selector {
    constexpr Selector(lv_style_selector_t selector = LV_PART_MAIN) : value(selector) {}
    constexpr Selector(lv_part_t part, lv_state_t state)
        : value(static_cast<lv_style_selector_t>(part) | static_cast<lv_style_selector_t>(state)) {}
    lv_style_selector_t value;
};

// Tag for wrapping an existing lv_obj_t* instead of creating a new object.
struct Wrap {};

// A non-owning handle to an LVGL object, as cheap to copy as a raw lv_obj_t*.
// LVGL owns the object and deletes it together with its parent, so creating
// widgets is fire and forget: UI::Label(parent).SetText("Hi");
// To delete a subtree from C++, e.g. a page or a dialog, hold its root in a UI::Owned.
//
// A handle doesn't notice when its object is deleted, so don't keep one longer
// than the object's root lives, e.g. keep it next to the UI::Owned of that root.
//
// Setters use C++23 "deducing this" so they chain while still returning the most
// derived type, e.g. UI::Label(s).SetTextColor(..).SetText(..). On named handles
// they return a reference, on temporaries a copy. Setters do nothing on a null handle.
class Object {
public:
    // A null handle, e.g. a class member that is assigned later.
    Object() = default;
    // Creates a plain lv_obj under `parent`. Like lv_obj_create(), nullptr creates a screen.
    explicit Object(lv_obj_t* parent) : obj_(lv_obj_create(parent)) {}
    // Wraps an existing object, e.g. one created by C code or the LVGL Editor.
    Object(Wrap, lv_obj_t* obj) : obj_(obj) {}

    lv_obj_t* get() const { return obj_; }
    explicit operator bool() const { return obj_ != nullptr; }

    template <typename Self>
    Self SetTextColor(this Self&& self, Color color, Selector selector = {}) {
        if(self) lv_obj_set_style_text_color(self.get(), color.value, selector.value);
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self SetBgColor(this Self&& self, Color color, Selector selector = {}) {
        if(self) lv_obj_set_style_bg_color(self.get(), color.value, selector.value);
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self SetBorderColor(this Self&& self, Color color, Selector selector = {}) {
        if(self) lv_obj_set_style_border_color(self.get(), color.value, selector.value);
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self SetTextFont(this Self&& self, const lv_font_t* font, Selector selector = {}) {
        if(self) lv_obj_set_style_text_font(self.get(), font, selector.value);
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self SetTextLetterSpace(this Self&& self, int32_t space, Selector selector = {}) {
        if(self) lv_obj_set_style_text_letter_space(self.get(), space, selector.value);
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self SetTextAlign(this Self&& self, lv_text_align_t align, Selector selector = {}) {
        if(self) lv_obj_set_style_text_align(self.get(), align, selector.value);
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self SetPos(this Self&& self, int32_t x, int32_t y) {
        if(self) lv_obj_set_pos(self.get(), x, y);
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self SetSize(this Self&& self, int32_t w, int32_t h) {
        if(self) lv_obj_set_size(self.get(), w, h);
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self AddEventCb(this Self&& self, lv_event_cb_t cb, lv_event_code_t code = LV_EVENT_CLICKED,
                    void* user_data = nullptr) {
        if(self) lv_obj_add_event_cb(self.get(), cb, code, user_data);
        return std::forward<Self>(self);
    }

    // Any other callable, e.g. a capturing lambda. It is kept alive as long as
    // the LVGL object. (Captureless lambdas use the overload above.)
    template <typename Self, typename F>
        requires(std::invocable<std::decay_t<F>&, lv_event_t*> && !std::convertible_to<F, lv_event_cb_t>)
    Self AddEventCb(this Self&& self, F&& cb, lv_event_code_t code = LV_EVENT_CLICKED) {
        if(self) {
            using Fn = std::decay_t<F>;
            auto* fn = new Fn(std::forward<F>(cb));
            lv_obj_add_event_cb(self.get(), [](lv_event_t* e) {
                (*static_cast<Fn*>(lv_event_get_user_data(e)))(e);
            }, code, fn);
            lv_obj_add_event_cb(self.get(), [](lv_event_t* e) {
                // Deferred, as the callable may be the one deleting the object.
                lv_async_call([](void* fn) { delete static_cast<Fn*>(fn); }, lv_event_get_user_data(e));
            }, LV_EVENT_DELETE, fn);
        }
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self Center(this Self&& self) {
        if(self) lv_obj_center(self.get());
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self Align(this Self&& self, lv_align_t align, int32_t x_ofs = 0, int32_t y_ofs = 0) {
        if(self) lv_obj_align(self.get(), align, x_ofs, y_ofs);
        return std::forward<Self>(self);
    }

private:
    lv_obj_t* obj_ = nullptr;
};

// The active screen, e.g. UI::ActiveScreen().SetBgColor(0x003a57).
inline Object ActiveScreen() { return Object(Wrap{}, lv_screen_active()); }

} // namespace UI
