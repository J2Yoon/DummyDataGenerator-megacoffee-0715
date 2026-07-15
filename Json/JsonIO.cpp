#include "JsonIO.h"

#include <filesystem>
#include <fstream>
#include <sstream>

namespace Json
{
    std::optional<std::string> FileIO::ReadAllText(const std::string& path)
    {
        std::ifstream file(path, std::ios::binary);
        if (!file.is_open())
        {
            return std::nullopt;
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

    bool FileIO::WriteAllText(const std::string& path, const std::string& content)
    {
        std::filesystem::path filePath(path);
        if (filePath.has_parent_path())
        {
            std::error_code errorCode;
            std::filesystem::create_directories(filePath.parent_path(), errorCode);
        }

        std::ofstream file(path, std::ios::binary | std::ios::trunc);
        if (!file.is_open())
        {
            return false;
        }

        file << content;
        return true;
    }
}
