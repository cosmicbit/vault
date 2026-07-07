#include <fstream>
#include <iterator>
#include <stdexcept>

#include "vault/utils/FileUtils.h"

namespace vault::utils
{
    std::string readFile(const std::filesystem::path& path)
    {
        std::ifstream file(path);

        if (!file)
        {
            throw std::runtime_error(
                "Failed to open file: " + path.string());
        }

        return {
            std::istreambuf_iterator<char>(file),
            std::istreambuf_iterator<char>()
        };
    }
}