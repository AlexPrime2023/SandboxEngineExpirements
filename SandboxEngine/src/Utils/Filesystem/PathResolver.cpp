#include "PathResolver.h"

#include <stdexcept>

std::filesystem::path PathResolver::s_BasePath = std::filesystem::current_path();

void PathResolver::setBasePath(const std::string& basePath)
{
    s_BasePath = std::filesystem::absolute(normalize(basePath));
}

std::string PathResolver::resolve(const std::string& relativePath)
{
    auto relative = normalize(relativePath);

    if (isAbsolute(relative))
        return relative.lexically_normal().string();

    auto full = (s_BasePath / relative).lexically_normal();
    return full.string();
}

std::string PathResolver::basePath()
{
    return s_BasePath.string();
}

std::filesystem::path PathResolver::normalize(const std::string& path)
{
    std::string s = path;
    for (char& c : s)
        if (c == '\\') c = '/';

    return std::filesystem::path(s);
}

bool PathResolver::isAbsolute(const std::filesystem::path& path)
{
    return path.is_absolute();
}
