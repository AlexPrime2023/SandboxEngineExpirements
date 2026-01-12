#pragma once
#include <filesystem>
#include <string>

class PathResolver
{
public:
    static void setBasePath(const std::string& basePath);

    static std::string resolve(const std::string& relativePath);

    static std::string basePath();

private:
    static std::filesystem::path s_BasePath;

    // Normalize the path string: replace "\" with "/", remove unnecessary characters
    static std::filesystem::path normalize(const std::string& path);

    static bool isAbsolute(const std::filesystem::path& path);
};
