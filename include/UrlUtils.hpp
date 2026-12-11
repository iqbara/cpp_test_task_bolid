#pragma once

#include <string>
#include <tuple>
#include <utility>
#include <cstddef>


class UrlUtils {
public:
    UrlUtils() = delete;
    static std::pair<std::string, std::string> splitUrl(const std::string& urlPath);
    static std::string getFileExtension(const std::string& urlPath);
    static std::string getFilename(const std::string& urlPath);
    static std::string getFileNameFromDisposition(const std::string& contentDisposition);

private:
    static std::tuple<std::size_t, std::size_t, std::size_t> getLastPathSegmentBounds_(const std::string& urlPath);
};
