#pragma once
#include "../ui_markup.h"
#include <string>

namespace rui {
struct DragSession {
    bool active = false;
    std::string payloadType;
    UIXValue payload;
    std::string label;
    int sourceComponentId = -1;
};
} // namespace rui
