#include "SDLB/SDLB_Keys.h"

#include "SDLB/SDLB_Log.h"
#include "SDL3/SDL.h"

bool Keys::keys[Keys::KEY_COUNT];
bool Keys::keys_down[Keys::KEY_COUNT];
bool Keys::keys_up[Keys::KEY_COUNT];

bool Keys::Init()
{
    Log::LogInfo("Initializing Keys...");
    Log::LogInfo("Keys initialized successfully.");
    return true;
}

bool Keys::Update()
{
    const bool* current_key_states = SDL_GetKeyboardState(nullptr);
    if (current_key_states == nullptr)
    {
        Log::LogError("Failed to get keyboard state.");
        return false;
    }

    for (unsigned short i = 0; i < KEY_COUNT; ++i)
    {
        const bool is_pressed = current_key_states[i] != 0;
        keys_down[i] = is_pressed && !keys[i];
        keys_up[i] = !is_pressed && keys[i];
        keys[i] = is_pressed;
    }
    return true;
}

bool Keys::GetKey(unsigned short key)
{
    if (key >= KEY_COUNT)
    {
        return false;
    }

    return keys[key];
}

bool Keys::GetKeyDown(unsigned short key)
{
    if (key >= KEY_COUNT)
    {
        return false;
    }

    return keys_down[key];
}

bool Keys::GetKeyUp(unsigned short key)
{
    if (key >= KEY_COUNT)
    {
        return false;
    }

    return keys_up[key];
}
