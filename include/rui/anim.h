#pragma once
#include <cmath>
#include <unordered_map>
#include <unordered_set>

namespace rui {
class AnimatedFloat {
public:
    explicit AnimatedFloat(float initial = 0.0f) : current_(initial), target_(initial) {}
    void Set(float target) { target_ = target; }
    void SnapTo(float value) { current_ = target_ = value; }
    void Update(float dt, float speed = 18.0f) {
        if (!(dt > 0.0f) || !(speed > 0.0f)) return;
        current_ += (target_ - current_) * -std::expm1(-dt * speed);
    }
    float Value() const { return current_; }
    float Target() const { return target_; }
    bool Settled(float epsilon = 0.01f) const { return std::abs(current_ - target_) <= epsilon; }
private:
    float current_, target_;
};

template <typename Key>
class AnimatedFloatMap {
public:
    void SetTarget(Key id, float target) {
        auto entry = values_.try_emplace(id, target);
        if (!entry.second) entry.first->second.Set(target);
    }
    void Update(float dt, float speed = 18.0f) {
        for (auto& entry : values_) entry.second.Update(dt, speed);
    }
    float Value(Key id, float fallback = 0.0f) const {
        const auto it = values_.find(id);
        return it == values_.end() ? fallback : it->second.Value();
    }
    void Prune(const std::unordered_set<Key>& stillPresent) {
        for (auto it = values_.begin(); it != values_.end();) {
            if (stillPresent.find(it->first) == stillPresent.end()) it = values_.erase(it);
            else ++it;
        }
    }
private:
    std::unordered_map<Key, AnimatedFloat> values_;
};
} // namespace rui
