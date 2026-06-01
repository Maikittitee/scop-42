#pragma once

#include <SDL.h>
#include <string>
#include <stdexcept>
#include <functional>

class Window {
public:
    Window(const std::string& title, int width, int height);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool shouldClose() const { return _shouldClose; }

    // onEvent is called for every SDL_Event before Window handles it
    void pollEvents(std::function<void(const SDL_Event&)> onEvent = nullptr);
    void clear();
    void present();

    int width()  const { return _width; }
    int height() const { return _height; }

private:
    SDL_Window*   _window    = nullptr;
    SDL_GLContext _glContext = nullptr;
    bool          _shouldClose = false;
    int           _width;
    int           _height;
};
