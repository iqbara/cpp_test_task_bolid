#include "../../include/fileHandlers/FilenameResolver.hpp"

#include <filesystem>
#include <regex>


namespace fs = std::filesystem;


std::string FilenameResolver::replaceUnsupportedSymbols(const std::string &filename) {
    static const std::regex unsupportedSymbols(R"regex([<>:"/\\|?*\x00-\x1F])regex");

    return std::regex_replace(filename, unsupportedSymbols, "_");
}

std::pair<std::string, std::string> FilenameResolver::splitFilename(const std::string &filename) {
    const auto pos = filename.rfind('.');

    if (pos == std::string::npos || pos == 0)
        return {filename, ""};

    return {
        filename.substr(0, pos),
        filename.substr(pos)
    };
}

std::string FilenameResolver::resolve(const std::string &targetDirectoryPath,
                                      const std::string &filename) {
    std::size_t counter = 0;

    const fs::path directoryPath = targetDirectoryPath;
    const auto [name, extension] = splitFilename(filename);
    std::string candidate = filename;

    while (fs::exists(directoryPath / candidate))
        candidate = (name + "(" + std::to_string(++counter) + ")").append(extension);

    return candidate;
}
