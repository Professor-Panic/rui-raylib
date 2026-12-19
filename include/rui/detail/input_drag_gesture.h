#pragma once
#include <cmath>

namespace rui::detail {
// A click is a text-edit gesture until the held pointer moves horizontally.
// No movement before the press, or after release, contributes to a drag.
class InputDragGesture {
public:
    static constexpr float Threshold = 4.0f;
    void Press(float x) { origin_ = x; pending_ = true; }
    void Cancel() { pending_ = false; }
    bool Pending() const { return pending_; }
    bool TryStart(float x, bool button_down, float& initial_delta) {
        if (!button_down) { Cancel(); return false; }
        if (!pending_ || std::abs(x - origin_) < Threshold) return false;
        initial_delta = x - origin_;
        Cancel();
        return true;
    }
private:
    float origin_ = 0.0f;
    bool pending_ = false;
};
} // namespace rui::detail
