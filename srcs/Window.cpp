#include "Window.hpp"
#include <OpenGL/gl3.h>

Window::Window(const std::string& title, int width, int height)
    : _width(width), _height(height)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        throw std::runtime_error(std::string("SDL_Init: ") + SDL_GetError());

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    _window = SDL_CreateWindow(
        title.c_str(),
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        width, height,
        SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN
    );
    if (!_window)
        throw std::runtime_error(std::string("SDL_CreateWindow: ") + SDL_GetError());

    _glContext = SDL_GL_CreateContext(_window);
    if (!_glContext)
        throw std::runtime_error(std::string("SDL_GL_CreateContext: ") + SDL_GetError());

    SDL_GL_SetSwapInterval(1);
    glViewport(0, 0, width, height);
}

Window::~Window()
{
    if (_glContext) SDL_GL_DeleteContext(_glContext);
    if (_window)   SDL_DestroyWindow(_window);
    SDL_Quit();
}

void Window::pollEvents(std::function<void(const SDL_Event&)> onEvent)
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (onEvent)
            onEvent(event);
        if (event.type == SDL_QUIT)
            _shouldClose = true;
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)
            _shouldClose = true;
    }
}

void Window::clear()
{
    glClearColor(0.118f, 0.118f, 0.118f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Window::present()
{
    SDL_GL_SwapWindow(_window);
}
