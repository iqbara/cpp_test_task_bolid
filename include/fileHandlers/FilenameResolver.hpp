#pragma once

#include <string>
#include <utility>


class FilenameResolver {
public:
    FilenameResolver() = delete;

    static std::string resolve(const std::string& targetDirectoryPath,
                               const std::string& filename);

    static std::pair<std::string, std::string> splitFilename(const std::string& filename);
    static std::string replaceUnsupportedSymbols(const std::string& filename);
};
