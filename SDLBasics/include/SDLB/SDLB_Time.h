#pragma once
#include <chrono>
#include <string>

class Time
{
public:
    /// <summary>
	/// Initializes the time management system
	/// </summary>
    static bool Init();

    /// <summary>
	/// Called at the end of every frame to update the time management system
	/// </summary>
    static bool Update();

    /// <summary>
	/// Amount of time passed since the last frame and the one before in seconds
	/// </summary>
    static double GetDeltaTime();

    /// <summary>
	/// Amount of time passed since the initialization of the Time class in seconds and the start of the current frame
	/// </summary>
    static double GetElapsedTime();

    /// <summary>
	/// Amount of time passed since the initialization of the Time class in seconds
	/// </summary>
    static double GetTrueElapsedTime();

    /// <summary>
    /// The time at the start of the current frame
    /// </summary>
    static double GetCurrentFrameStartTime();

    /// <summary>
    /// Amount of time that has passed since the epoch (1 Jan 1970) in seconds
    /// </summary>
    static double GetCurrentTime();

    /// <summary>
	/// Gets the current date and time as a string
	/// </summary>
    static std::string GetDateTimeString();

    /// <summary>
    /// Sets the target frame rate for the program
    /// Setting this value to 0 will disable frame rate limiting
    /// </summary>
    static void SetFrameRate(double target_frame_rate);

private:
    static double delta_time;
    static double elapsed_time;
    static double current_frame_start_time;
    static std::chrono::steady_clock::time_point previous_frame_start;
    static std::chrono::steady_clock::time_point start_time;
    static double target_frame_rate;
    static unsigned long long frame_count;
};
