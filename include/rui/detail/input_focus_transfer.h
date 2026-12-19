#pragma once
#include <vector>

namespace rui::detail {
// Entry exposes focused, commit_blur, blur_data and edit_active. Keep a
// separate list of losing editors and assign the new focus before dispatching;
// callbacks then run before the newly focused widget processes input.
template <typename Entry>
void ApplyInputFocusTransfer(const std::vector<Entry>& entries, bool* target,
                             bool text_only = false) {
    std::vector<Entry> lost;
    for(const Entry& entry : entries) {
        if(!entry.focused || entry.focused == target) continue;
        const bool active_edit = entry.edit_active && *entry.edit_active;
        if(text_only && !active_edit) continue;
        if((*entry.focused || active_edit) && entry.commit_blur) lost.push_back(entry);
        *entry.focused = false;
    }
    if(target) *target = true;
    for(const Entry& entry : lost) entry.commit_blur(entry.blur_data);
}
} // namespace rui::detail
