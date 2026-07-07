#pragma once

#include <filesystem>
#include <string>

namespace vault::utils
{
    std::string readFile(const std::filesystem::path& path);
}