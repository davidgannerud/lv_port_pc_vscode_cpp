#pragma once

#include "lvgl/lvgl.h"
#include <concepts>
#include <utility>
#include "obj.h"

namespace UI {

// Owns the root of a widget tree, e.g. a screen, page or dialog: deletes it, and
// with it all its children, when going out of scope. Move-only. If LVGL deletes
// the object first (e.g. with its parent), this becomes empty instead.
// Destroy it before lv_deinit() and, with LV_USE_OS, while holding lv_lock().
//
//   UI::Owned<UI::Object> page{UI::Object(screen).SetSize(200, 100)};
//   UI::Label(page.get()).SetText("Inside the page");
//   page->Center();
template <std::derived_from<Object> T>
class [[nodiscard]] Owned {
public:
    Owned() = default;
    explicit Owned(T handle) : handle_(handle) { Track(); }

    Owned(const Owned&) = delete;
    Owned& operator=(const Owned&) = delete;

    Owned(Owned&& other) noexcept : handle_(other.Release()) { Track(); }
    Owned& operator=(Owned&& other) noexcept {
        if(this != &other) {
            Reset();
            handle_ = other.Release();
            Track();
        }
        return *this;
    }

    ~Owned() { Reset(); }

    // The owned object, or a null handle if empty or LVGL already deleted it.
    T& operator*() { return handle_; }
    const T& operator*() const { return handle_; }
    T* operator->() { return &handle_; }
    const T* operator->() const { return &handle_; }
    lv_obj_t* get() const { return handle_.get(); }
    explicit operator bool() const { return static_cast<bool>(handle_); }

    // Give up ownership: the object now lives and dies with its LVGL parent.
    T Release() {
        Untrack();
        return std::exchange(handle_, T{});
    }

    // Delete the object, and its children, now.
    void Reset() {
        if(T handle = Release()) lv_obj_delete(handle.get());
    }

private:
    // Watch for LVGL deleting the object so the destructor never deletes it twice.
    static void OnDelete(lv_event_t* e) {
        static_cast<Owned*>(lv_event_get_user_data(e))->handle_ = T{};
    }
    void Track() {
        if(handle_) lv_obj_add_event_cb(handle_.get(), OnDelete, LV_EVENT_DELETE, this);
    }
    void Untrack() {
        if(handle_) lv_obj_remove_event_cb_with_user_data(handle_.get(), OnDelete, this);
    }

    T handle_;
};

// Takes ownership of a just built object, deducing its type:
//   auto popup = UI::Own(UI::Label(lv_layer_top()).SetText("Saved").Center());
template <std::derived_from<Object> T>
Owned<T> Own(T handle) {
    return Owned<T>(handle);
}

} // namespace UI
