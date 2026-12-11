#include "../../include/fileHandlers/FilenameResolver.hpp"

#include <filesystem>
#include <regex>


namespace fs = std::filesystem;


std::string FilenameResolver::replaceUnsupportedSymbols(
    const std::string &filename
) {
    static const std::regex unsupportedSymbols(
        R"regex([<>:"/\\|?*\x00-\x1F])regex"
    );

    static const std::regex reservedNames(
        R"(^(CON|PRN|AUX|NUL|COM[1-9]|LPT[1-9])(\.|$))",
        std::regex::icase
    );

    std::string result = std::regex_replace(
        filename, unsupportedSymbols, "_"
    );

    // Замена точек и пробелов в конце имени
    for (auto it = result.rbegin(); it != result.rend(); ++it) {
        if (*it != '.' && *it != ' ')
            break;

        *it = '_';
    }

    // Обработка зарезервированных имён Windows
    if (std::regex_search(result, reservedNames))
        result.insert(0, "_");

    return result;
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
