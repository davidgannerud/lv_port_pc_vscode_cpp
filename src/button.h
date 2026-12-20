#pragma once

#include "lvgl/lvgl.h"
#include <string>
#include "obj.h"
#include "label.h"

namespace UI {
class Button : public Object {
public:
    Button() = default;
    explicit Button(lv_obj_t* parent) : Object(Wrap{}, lv_button_create(parent)) {}
    Button(Wrap, lv_obj_t* obj) : Object(Wrap{}, obj) {}

    // A button has no text of its own: show it in a centered child label,
    // created on first use and reused afterwards.
    template <typename Self>
    Self SetText(this Self&& self, const char* text) {
        if(!self) return std::forward<Self>(self);
        if(lv_obj_t* label = lv_obj_get_child_by_type(self.get(), 0, &lv_label_class)) {
            lv_label_set_text(label, text);
        } else {
            Label(self.get()).SetText(text).Center();
        }
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self SetText(this Self&& self, const std::string& text) {
        return std::forward<Self>(self).SetText(text.c_str());
    }
};
} // namespace UI
