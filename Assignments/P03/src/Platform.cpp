#include "Platform.h"

#include <filesystem>
#include <system_error>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shellapi.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <spawn.h>
#include <sys/wait.h>
extern char** environ;
#endif

bool openInDefaultViewer(const std::string& path) {
    if (path.empty()) {
        return false;
    }
    std::error_code error;
    const auto absolutePath = std::filesystem::absolute(path, error);
    if (error) {
        return false;
    }

    // Pass the filename directly to the operating system without a shell.
#if defined(_WIN32)
    const auto result = ShellExecuteW(nullptr, L"open", absolutePath.c_str(),
                                      nullptr, nullptr, SW_SHOWNORMAL);
    return reinterpret_cast<INT_PTR>(result) > 32;
#else
#if defined(__APPLE__)
    char program[] = "/usr/bin/open";
#else
    char program[] = "xdg-open";
#endif
    std::string filename = absolutePath.string();
    char* arguments[] = {program, filename.data(), nullptr};
    posix_spawn_file_actions_t actions;
    if (posix_spawn_file_actions_init(&actions) != 0) {
        return false;
    }
    int result = posix_spawn_file_actions_addopen(&actions, 2, "/dev/null", O_WRONLY, 0);
    pid_t process = 0;
    if (result == 0) {
        result = posix_spawnp(&process, program, &actions, nullptr, arguments, environ);
    }
    posix_spawn_file_actions_destroy(&actions);
    if (result != 0) {
        return false;
    }

    int status = 0;
    pid_t waited;
    do {
        waited = waitpid(process, &status, 0);
    } while (waited == -1 && errno == EINTR);
    return waited == process && WIFEXITED(status) && WEXITSTATUS(status) == 0;
#endif
}
