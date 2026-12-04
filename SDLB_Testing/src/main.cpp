#include <SDLB/SDLB.h>

#include <chrono>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
void Require(const bool condition, const std::string& message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

void TestFileSystem()
{
    const std::string unique_suffix = std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count());
    const std::filesystem::path file_path = std::filesystem::current_path()
        / ("SDLB_Testing_FileSystem_" + unique_suffix + ".txt");
    struct FileCleanup
    {
        std::filesystem::path path;
        ~FileCleanup()
        {
            std::error_code error;
            std::filesystem::remove(path, error);
        }
    } cleanup{file_path};

    std::fstream created_file = FileSystem::Create(file_path.string(), FileMode::Write);
    Require(created_file.is_open(), "FileSystem::Create should create and open a file");
    created_file << "SDLBasics";
    FileSystem::Close(created_file);
    Require(!created_file.is_open(), "FileSystem::Close should close the file");

    std::fstream appended_file = FileSystem::Open(file_path.string(), FileMode::Append);
    Require(appended_file.is_open(), "FileSystem::Open should open an existing file for append");
    appended_file << " testing";
    FileSystem::Close(appended_file);

    std::fstream read_file = FileSystem::Open(file_path.string(), FileMode::Read);
    Require(read_file.is_open(), "FileSystem::Open should open an existing file for reading");
    std::string contents;
    std::getline(read_file, contents);
    FileSystem::Close(read_file);
    Require(contents == "SDLBasics testing", "FileSystem should preserve written and appended contents");

    const std::filesystem::path missing_path = file_path.string() + ".missing";
    std::fstream missing_file = FileSystem::Open(missing_path.string(), FileMode::Read);
    Require(!missing_file.is_open(), "FileSystem::Open should fail for a missing file");
}

void TestTime()
{
    Require(Time::GetDeltaTime() == 0.0, "Time should start with a zero delta time");
    Require(Time::GetElapsedTime() == 0.0, "Time should start with zero elapsed frame time");
    Time::SetFrameRate(0.0);
    Require(SDLB::Update(), "SDLB::Update should update the library successfully");
    Require(std::isfinite(Time::GetDeltaTime()) && Time::GetDeltaTime() >= 0.0,
        "Time::GetDeltaTime should return a finite non-negative value");
    Require(std::isfinite(Time::GetElapsedTime()) && Time::GetElapsedTime() >= 0.0,
        "Time::GetElapsedTime should return a finite non-negative value");
    Require(std::isfinite(Time::GetTrueElapsedTime()) && Time::GetTrueElapsedTime() >= Time::GetElapsedTime(),
        "Time::GetTrueElapsedTime should include the elapsed frame time");
    Require(!Time::GetDateTimeString().empty(), "Time::GetDateTimeString should return a value");
}

void TestInputBounds()
{
    Require(!Keys::GetKey(512), "Keys should reject an out-of-range key index");
    Require(!Keys::GetKeyDown(512), "Keys should reject an out-of-range key-down index");
    Require(!Keys::GetKeyUp(512), "Keys should reject an out-of-range key-up index");

    Require(!Mouse::GetButton(5), "Mouse should reject an out-of-range button index");
    Require(!Mouse::GetButtonDown(5), "Mouse should reject an out-of-range button-down index");
    Require(!Mouse::GetButtonUp(5), "Mouse should reject an out-of-range button-up index");
    Require(std::isfinite(Mouse::GetX()) && std::isfinite(Mouse::GetY()),
        "Mouse coordinates should be finite");
    Require(std::isfinite(Mouse::GetDeltaX()) && std::isfinite(Mouse::GetDeltaY()),
        "Mouse deltas should be finite");
}

void TestWindow()
{
    Window uncreated_window;
    Require(uncreated_window.GetWidth() == 0 && uncreated_window.GetHeight() == 0,
        "An uncreated window should have zero dimensions");
    Require(!uncreated_window.Update(), "An uncreated window should not update");

    Window window;
    Require(window.Create("SDLB_Testing", 320, 240), "Window::Create should create a window");
    Require(window.GetWidth() == 320 && window.GetHeight() == 240,
        "Window should report its created dimensions");
    window.SetTitle("SDLB_Testing Updated");
    window.Resize(640, 480);
    Require(window.GetWidth() == 640 && window.GetHeight() == 480,
        "Window should report resized dimensions");
}
}

int main()
{
    try
    {
        Require(SDLB::Init(), "SDLB::Init should initialize the library");
        Require(!FileSystem::GetExecutablePath().empty(), "FileSystem should provide the executable path");
        Require(std::filesystem::exists(FileSystem::GetExecutablePath()),
            "FileSystem executable path should point to an existing file");
        Require(!FileSystem::GetExecutableDirectory().empty(), "FileSystem should provide the executable directory");

        TestFileSystem();
        TestTime();
        TestInputBounds();
        TestWindow();

        Require(Log::Exit(), "Log::Exit should save the log successfully");
        std::cout << "All SDLBasics tests passed.\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "SDLBasics test failure: " << error.what() << '\n';
        return 1;
    }
}