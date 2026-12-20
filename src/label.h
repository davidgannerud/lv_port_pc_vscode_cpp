#pragma once

#include "lvgl/lvgl.h"
#include <string>
#include "obj.h"

namespace UI {
class Label : public Object {
public:
    Label() = default;
    explicit Label(lv_obj_t* parent) : Object(Wrap{}, lv_label_create(parent)) {}
    Label(Wrap, lv_obj_t* obj) : Object(Wrap{}, obj) {}

    template <typename Self>
    Self SetText(this Self&& self, const char* text) {
        if(self) lv_label_set_text(self.get(), text);
        return std::forward<Self>(self);
    }

    template <typename Self>
    Self SetText(this Self&& self, const std::string& text) {
        return std::forward<Self>(self).SetText(text.c_str());
    }
};
} // namespace UI
