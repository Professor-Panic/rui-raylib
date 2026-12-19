#pragma once
#include <utility>

namespace rui::detail {
// Input-independent frame lifecycle. Context owns one of these and supplies
// raylib input at its update boundaries. Session must be default-constructible.
template <typename Session>
class DragSessionState {
public:
    bool Begin(Session session) {
        if (session_.active) return false;
        session_ = std::move(session);
        session_.active = true;
        hover_accepts_ = false;
        captured_frame_ = true;
        return true;
    }
    const Session* Current() const { return session_.active ? &session_ : nullptr; }
    void End() {
        if (session_.active) captured_frame_ = true;
        session_ = {};
        hover_accepts_ = false;
    }
    void BeginFrame(bool cancel) {
        captured_frame_ = session_.active;
        hover_accepts_ = false;
        if (cancel) End();
    }
    void FinishFrame(bool button_down, bool button_released) {
        // Target updates see the session on release. Only unclaimed releases
        // are cleared here, after the entire traversal.
        if (session_.active && (!button_down || button_released)) End();
    }
    void SetHoverAccepts(bool accepts) { if (session_.active) hover_accepts_ = accepts; }
    bool HoverAccepts() const { return hover_accepts_; }
    bool CapturedThisFrame() const { return session_.active || captured_frame_; }
private:
    Session session_{};
    bool hover_accepts_ = false;
    bool captured_frame_ = false;
};
} // namespace rui::detail
