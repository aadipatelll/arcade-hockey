#include "render/Window.hpp"

#include <raylib.h>

#include <stdexcept>

namespace hockey {

Window::Window(const char* title) {
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(kWidth, kHeight, title);
    if (!IsWindowReady()) {
        throw std::runtime_error("Could not open the game window");
    }
    SetExitKey(KEY_NULL);  // Esc pauses; the game decides when it quits.
}

Window::~Window() {
    CloseWindow();
}

bool Window::shouldClose() const {
    return WindowShouldClose();
}

}  // namespace hockey
