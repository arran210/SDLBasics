#include "SDLB/SDLB_Window.h"

#include "SDL3/SDL.h"
#include "../../include/SDLB/SDLB_Log.h"

Window::Window(const std::string& title, const int width, const int height)
{
    Create(title, width, height);
}

Window::~Window()
{
    if (window != nullptr)
    {
        SDL_DestroyWindow(window);
    }
}

bool Window::Update() const
{
    if (window == nullptr)
    {
        Log::LogError("Cannot update a window before it has been created.");
        return false;
    }

    if (!SDL_UpdateWindowSurface(window))
    {
        Log::LogError("Failed to update window surface: " + std::string(SDL_GetError()));
        return false;
    }

    return true;
}

bool Window::Create(const std::string& title, const int width, const int height)
{
    SDL_Window* new_window = SDL_CreateWindow(title.c_str(), width, height, 0);
    if (new_window == nullptr)
    {
        Log::LogError("Failed to create window: " + std::string(SDL_GetError()));
        return false;
    }

    if (window != nullptr)
    {
        SDL_DestroyWindow(window);
    }
    window = new_window;

    Log::LogInfo(
        "Window created successfully: " + title + " (" + std::to_string(width) + "x" + std::to_string(height) + ")");
    return true;
}

void Window::SetTitle(const std::string& title) const
{
    if (window != nullptr && !SDL_SetWindowTitle(window, title.c_str()))
    {
        Log::LogError("Failed to set window title: " + std::string(SDL_GetError()));
    }
}

void Window::Resize(const int width, const int height) const
{
    if (window != nullptr && !SDL_SetWindowSize(window, width, height))
    {
        Log::LogError("Failed to resize window: " + std::string(SDL_GetError()));
    }
}

int Window::GetWidth() const
{
    if (window == nullptr)
    {
        return 0;
    }

    int width = 0;
    if (!SDL_GetWindowSize(window, &width, nullptr))
    {
        Log::LogError("Failed to get window width: " + std::string(SDL_GetError()));
        return 0;
    }
    return width;
}

int Window::GetHeight() const
{
    if (window == nullptr)
    {
        return 0;
    }

    int height = 0;
    if (!SDL_GetWindowSize(window, nullptr, &height))
    {
        Log::LogError("Failed to get window height: " + std::string(SDL_GetError()));
        return 0;
    }
    return height;
}
