#include "SDLB/SDLB_FileSystem.h"
#include "SDLB/SDLB_Log.h"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#elif defined(__linux__)
#include <sys/types.h>
#include <unistd.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif
#include <filesystem>


std::string FileSystem::executable_path;
std::string FileSystem::executable_directory;

bool FileSystem::Init()
{
    Log::LogInfo("Initializing FileSystem...");

#ifdef _WIN32
    std::vector<char> buffer(MAX_PATH);
    DWORD length = 0;
    while (true)
    {
        length = GetModuleFileNameA(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (length == 0)
        {
            Log::LogError("File system failed to retrieve the executable path.");
            return false;
        }

        if (length < buffer.size())
        {
            break;
        }

        const std::size_t max_buffer_size = (std::numeric_limits<DWORD>::max)();
        if (buffer.size() >= max_buffer_size)
        {
            Log::LogError("Executable path is too long to retrieve.");
            return false;
        }
        const std::size_t next_size = buffer.size() > max_buffer_size / 2 ? max_buffer_size : buffer.size() * 2;
        buffer.resize(next_size);
    }
    executable_path.assign(buffer.data(), length);
    executable_directory = std::filesystem::path(executable_path).parent_path().string();

#elif __linux__
    std::vector<char> buffer(4096);
    ssize_t length = 0;
    while (true)
    {
        length = readlink("/proc/self/exe", buffer.data(), buffer.size());
        if (length < 0)
        {
            Log::LogError("File system failed to retrieve the executable path.");
            return false;
        }

        if (static_cast<std::size_t>(length) < buffer.size())
        {
            break;
        }

        if (buffer.size() > (std::numeric_limits<std::size_t>::max)() / 2)
        {
            Log::LogError("Executable path is too long to retrieve.");
            return false;
        }
        buffer.resize(buffer.size() * 2);
    }
    executable_path.assign(buffer.data(), static_cast<std::size_t>(length));
    executable_directory = std::filesystem::path(executable_path).parent_path().string();

#elif defined(__APPLE__)
    std::uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);

    std::string buffer(size, '\0');
    if (size == 0 || _NSGetExecutablePath(buffer.data(), &size) != 0)
    {
        Log::LogError("File system failed to retrieve the executable path.");
        return false;
    }
    std::error_code error;
    const std::filesystem::path canonical_path = std::filesystem::canonical(buffer.c_str(), error);
    if (error)
    {
        Log::LogError("File system failed to resolve the executable path: " + error.message());
        return false;
    }
    executable_path = canonical_path.string();
    executable_directory = canonical_path.parent_path().string();

#else
    Log::LogError("File system does not support this platform.");
    return false;
#endif

    Log::LogInfo("Executable Path is: " + executable_path);

    Log::LogInfo("FileSystem initialized successfully.");
    return true;
}

std::fstream FileSystem::Create(const std::string& path, const FileMode mode)
{
    if (mode != FileMode::Read && mode != FileMode::Write && mode != FileMode::Append)
    {
        Log::LogError("Invalid file mode for: " + path);
        return std::fstream{};
    }

    std::ofstream file(path, std::ios::out | std::ios::app);
    if (!file.is_open())
    {
        Log::LogError("File failed to create: " + path);
        return std::fstream{};
    }
    file.close();
    if (file.fail())
    {
        Log::LogError("Failed to finish creating file: " + path);
        return std::fstream{};
    }

    return Open(path, mode);
}

std::fstream FileSystem::Open(const std::string& path, const FileMode mode)
{
    std::error_code error;
    if (!std::filesystem::exists(path, error))
    {
        Log::LogError(error ? "Failed to check file existence: " + path + ": " + error.message()
                            : "File does not exist: " + path);
        return std::fstream{};
    }

    std::ios::openmode open_mode = std::ios::in;

    switch (mode)
    {
    case FileMode::Read:
        open_mode = std::ios::in;
        break;

    case FileMode::Write:
        open_mode = std::ios::out;
        break;

    case FileMode::Append:
        open_mode = std::ios::out | std::ios::app;
        break;

    default:
        Log::LogError("Invalid file mode for: " + path);
        return std::fstream{};
    }

    std::fstream file = std::fstream(path, open_mode);

    if (!file.is_open())
    {
        Log::LogError("File failed to open: " + path);
        return std::fstream{};
    }

    return file;
}

void FileSystem::Close(std::fstream& file)
{
    file.close();
}

const std::string& FileSystem::GetExecutablePath()
{
    return executable_path;
}

const std::string& FileSystem::GetExecutableDirectory()
{
    return executable_directory;
}