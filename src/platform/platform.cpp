/**
 * Implémentation du module plateforme
 */

#include "platform.hpp"
#include <iostream>
#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#include <shlobj.h>
#endif

namespace Platform {

void Initialize() {
    std::cout << "Initialisation de la plateforme..." << std::endl;
    
#ifdef _WIN32
    SetupFonts();
#endif
}

void Shutdown() {
    std::cout << "Nettoyage de la plateforme..." << std::endl;
}

std::string GetConfigPath() {
#ifdef _WIN32
    char path[MAX_PATH];
    if (SHGetFolderPathA(NULL, CSIDL_APPDATA, NULL, 0, path) == S_OK) {
        return std::string(path) + "\\GoRecord";
    }
    return ".";
#else
    const char* home = getenv("HOME");
    if (home) {
        return std::string(home) + "/.config/gorecord";
    }
    return ".";
#endif
}

std::string GetResourcePath() {
    return "resources";
}

std::string GetCachePath() {
#ifdef _WIN32
    char path[MAX_PATH];
    if (SHGetFolderPathA(NULL, CSIDL_LOCAL_APPDATA, NULL, 0, path) == S_OK) {
        return std::string(path) + "\\GoRecord\\cache";
    }
    return "./cache";
#else
    const char* home = getenv("HOME");
    if (home) {
        return std::string(home) + "/.cache/gorecord";
    }
    return "./cache";
#endif
}

std::string GetLogPath() {
#ifdef _WIN32
    char path[MAX_PATH];
    if (SHGetFolderPathA(NULL, CSIDL_LOCAL_APPDATA, NULL, 0, path) == S_OK) {
        return std::string(path) + "\\GoRecord\\logs";
    }
    return "./logs";
#else
    const char* home = getenv("HOME");
    if (home) {
        return std::string(home) + "/.local/share/gorecord/logs";
    }
    return "./logs";
#endif
}

void SetupFonts() {
#ifdef _WIN32
    std::cout << "Configuration des polices Windows..." << std::endl;
    // Configuration des polices pour Windows
#endif
}

bool IsWindows() {
#ifdef _WIN32
    return true;
#else
    return false;
#endif
}

bool IsLinux() {
#ifdef __linux__
    return true;
#else
    return false;
#endif
}

bool IsMacOS() {
#ifdef __APPLE__
    return true;
#else
    return false;
#endif
}

} // namespace Platform
