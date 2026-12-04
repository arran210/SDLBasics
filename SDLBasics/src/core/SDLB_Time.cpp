#include "SDLB/SDLB_Time.h"

#include "SDLB/SDLB_Log.h"

#include <chrono>
#include <cmath>
#include <format>
#include <thread>

double Time::delta_time = 0.0;
double Time::elapsed_time = 0.0;
double Time::current_frame_start_time = 0.0;
std::chrono::steady_clock::time_point Time::previous_frame_start;
std::chrono::steady_clock::time_point Time::start_time;
double Time::target_frame_rate = 0.0;
unsigned long long Time::frame_count = 0;

bool Time::Init()
{
    Log::LogInfo("Initializing Time management system...");

    delta_time = 0.0;
    elapsed_time = 0.0;
    previous_frame_start = std::chrono::steady_clock::now();
    start_time = previous_frame_start;
    current_frame_start_time = GetCurrentTime();
    frame_count = 0;

    Log::LogInfo("Time management system initialized successfully.");

    return true;
}

bool Time::Update()
{
    // Pre update - stuff to be done "before the end of the previous frame"
    if (target_frame_rate != 0.0)
    {
        const auto frame_duration = std::chrono::duration<double>(1.0 / target_frame_rate);
        const auto wake_time = previous_frame_start + frame_duration;
        std::this_thread::sleep_until(wake_time);
    }

    // Post update - stuff to be done "after the end of the previous frame" otherwise: "the current frame"
    const auto current_frame_start = std::chrono::steady_clock::now();
    const double current_time = GetCurrentTime();
    current_frame_start_time = current_time;

    delta_time = std::chrono::duration<double>(current_frame_start - previous_frame_start).count();
    elapsed_time = std::chrono::duration<double>(current_frame_start - start_time).count();

    previous_frame_start = current_frame_start;

    frame_count++;

    return true;
}

double Time::GetDeltaTime()
{
    return delta_time;
}

double Time::GetElapsedTime()
{
    return elapsed_time;
}

double Time::GetTrueElapsedTime()
{
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start_time).count();
}

double Time::GetCurrentFrameStartTime()
{
    return current_frame_start_time;
}

double Time::GetCurrentTime()
{
    const auto now = std::chrono::system_clock::now();

    return std::chrono::duration<double>(now.time_since_epoch()).count();
}

std::string Time::GetDateTimeString()
{
    auto now = std::chrono::system_clock::now();
    auto str = std::format("{:%d/%m/%Y %H:%M:%S}", now);

    return str;
}

void Time::SetFrameRate(double new_target_frame_rate)
{
    if (new_target_frame_rate == 0.0)
    {
        target_frame_rate = 0.0;
        return;
    }

    if (!std::isfinite(new_target_frame_rate) || new_target_frame_rate < 0.0)
    {
        Log::LogWarning("Attempted to set frame rate to an invalid value");
        return;
    }

    target_frame_rate = new_target_frame_rate;
}
