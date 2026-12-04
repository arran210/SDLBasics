#pragma once

class Mouse
{
public:
    /// <summary>
    /// Initialises the mouse input system
    /// </summary>
    static bool Init();

    /// <summary>
    /// Updates the mouse input system each frame
    /// </summary>
    static bool Update();

    /// <summary>
    /// Checks if the zero-based mouse button index is down (valid range: 0-4; 0 is SDL button 1)
    /// </summary>
    static bool GetButton(unsigned short button);

    /// <summary>
    /// Checks if the zero-based mouse button index was pushed this frame (valid range: 0-4)
    /// </summary>
    static bool GetButtonDown(unsigned short button);

    /// <summary>
    /// Checks if the zero-based mouse button index was released this frame (valid range: 0-4)
    /// </summary>
    static bool GetButtonUp(unsigned short button);

    /// <summary>
    /// Gets the X position of the mouse pointer
    /// </summary>
    static float GetX();

    /// <summary>
    /// Gets the Y position of the mouse pointer
    /// </summary>
    static float GetY();

    /// <summary>
    /// Gets the X Delta of the mouse pointer
    /// </summary>
    static float GetDeltaX();

    /// <summary>
    /// Gets the Y Delta of the mouse pointer
    /// </summary>
    static float GetDeltaY();

private:
    static constexpr unsigned short BUTTON_COUNT = 5;
    static bool buttons[BUTTON_COUNT];
    static bool buttons_down[BUTTON_COUNT];
    static bool buttons_up[BUTTON_COUNT];
    static float x;
    static float y;
    static float delta_x;
    static float delta_y;
};