#pragma once

class Keys
{
public:
    /// <summary>
    /// Initialises the key input system
    /// </summary>
    static bool Init();

    /// <summary>
    /// Updates the key input system
    /// </summary>
    static bool Update();

    /// <summary>
    /// Checks if the inputted SDL scancode is currently down (valid range: 0-511)
    /// </summary>
    static bool GetKey(unsigned short key);

    /// <summary>
    /// Checks if the inputted SDL scancode has been pressed this frame (valid range: 0-511)
    /// </summary>
    static bool GetKeyDown(unsigned short key);

    /// <summary>
    /// Checks if the inputted SDL scancode has been released this frame (valid range: 0-511)
    /// </summary>
    static bool GetKeyUp(unsigned short key);

private:
    static constexpr unsigned short KEY_COUNT = 512;
    static bool keys[KEY_COUNT];
    static bool keys_down[KEY_COUNT];
    static bool keys_up[KEY_COUNT];
};