#pragma once

namespace hockey {

// RAII owner of the raylib window: open for exactly as long as this object lives.
class Window {
public:
    static constexpr int kWidth = 1280;
    static constexpr int kHeight = 720;

    explicit Window(const char* title);
    ~Window();
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    [[nodiscard]] bool shouldClose() const;
};

}  // namespace hockey
