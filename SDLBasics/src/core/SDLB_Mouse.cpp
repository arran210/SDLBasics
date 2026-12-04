#include "SDLB/SDLB_Mouse.h"

#include "SDLB/SDLB_Log.h"
#include "SDL3/SDL.h"

bool Mouse::buttons[Mouse::BUTTON_COUNT];
bool Mouse::buttons_down[Mouse::BUTTON_COUNT];
bool Mouse::buttons_up[Mouse::BUTTON_COUNT];
float Mouse::x;
float Mouse::y;
float Mouse::delta_x;
float Mouse::delta_y;

bool Mouse::Init()
{
    Log::LogInfo("Initializing Mouse...");
    Log::LogInfo("Mouse initialized successfully.");
    return true;
}

bool Mouse::Update()
{
    float current_x, current_y;
    const unsigned int mouse_state = SDL_GetMouseState(&current_x, &current_y);

    delta_x = current_x - x;
    delta_y = current_y - y;

    x = current_x;
    y = current_y;

    for (unsigned short i = 0; i < BUTTON_COUNT; ++i)
    {
        const bool is_pressed = (mouse_state & SDL_BUTTON_MASK(i + 1)) != 0;
        buttons_down[i] = is_pressed && !buttons[i];
        buttons_up[i] = !is_pressed && buttons[i];
        buttons[i] = is_pressed;
    }
    return true;
}

bool Mouse::GetButton(unsigned short button)
{
    if (button >= BUTTON_COUNT)
    {
        return false;
    }

    return buttons[button];
}

bool Mouse::GetButtonDown(unsigned short button)
{
    if (button >= BUTTON_COUNT)
    {
        return false;
    }

    return buttons_down[button];
}

bool Mouse::GetButtonUp(unsigned short button)
{
    if (button >= BUTTON_COUNT)
    {
        return false;
    }

    return buttons_up[button];
}

float Mouse::GetX()
{
    return x;
}

float Mouse::GetY()
{
    return y;
}

float Mouse::GetDeltaX()
{
    return delta_x;
}

float Mouse::GetDeltaY()
{
    return delta_y;
}