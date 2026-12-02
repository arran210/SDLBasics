#include "SDLB/SDLB_Time.h"

#include "SDLB/SDLB_Log.h"

#include <chrono>
#include <format>
#include <thread>

double Time::delta_time = 0.0;
double Time::elapsed_time = 0.0;
double Time::current_frame_start_time = 0.0;
double Time::previous_frame_start_time = 0.0;
double Time::start_time = 0.0;
double Time::target_frame_rate = 0.0;
unsigned long long Time::frame_count = 0;

bool Time::Init()
{
    Log::LogInfo("Initializing Time management system...");

    delta_time = 0.0;
    elapsed_time = 0.0;
    previous_frame_start_time = GetCurrentTime();
    start_time = GetCurrentTime();
    frame_count = 0;

    Log::LogInfo("Time management system initialized successfully.");

    return true;
}

bool Time::Update()
{
    // Pre update - stuff to be done "before the end of the previous frame"
    if (target_frame_rate != 0.0)
    {
        const auto wake_time = std::chrono::system_clock::time_point(
            std::chrono::duration_cast<std::chrono::system_clock::duration>(
                std::chrono::duration<double>(current_frame_start_time)));
        std::this_thread::sleep_until(wake_time);
    }

    // Post update - stuff to be done "after the end of the previous frame" otherwise: "the current frame"
    const double current_time = GetCurrentTime();
    current_frame_start_time = current_time;

    delta_time = current_time - previous_frame_start_time;
    elapsed_time = current_time - start_time;

    previous_frame_start_time = current_time;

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
    return GetCurrentTime() - start_time;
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
    if (new_target_frame_rate <= 0.0)
    {
        Log::LogWarning("Attempted to set frame rate to negative value");
        return;
    }

    target_frame_rate = new_target_frame_rate;
}
