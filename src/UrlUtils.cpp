#include "../include/UrlUtils.hpp"

#include <regex>
#include <stdexcept>


std::pair<std::string, std::string> UrlUtils::splitUrl(const std::string &urlPath) {
    const auto basePosStart = urlPath.find("://");
    if (basePosStart == std::string::npos)
        throw std::runtime_error("Невалидный URL: " + urlPath);

    // https://bolid.ru#id=5/
    const auto endPosStart = urlPath.find_first_of("/#?", basePosStart + 3);

    const std::string baseUrl = urlPath.substr(0, endPosStart);
    std::string targetRequest = (endPosStart == std::string::npos) ? "/" : urlPath.substr(endPosStart);

    if (const auto hashtagPos = targetRequest.find('#'); hashtagPos != std::string::npos)
        targetRequest.erase(hashtagPos);
    if (targetRequest.empty() || targetRequest.front() == '?')
        targetRequest.insert(0, "/");

    return {baseUrl, targetRequest};
}

std::tuple<std::size_t, std::size_t, std::size_t> UrlUtils::getLastPathSegmentBounds_(const std::string &urlPath) {
    const auto schemePos = urlPath.find("://");

    if (schemePos == std::string::npos)
        throw std::runtime_error("Невалидный URL: " + urlPath);

    auto endPos = urlPath.find_first_of("?#");

    if (endPos == std::string::npos)
        endPos = urlPath.size();

    if (const auto pathPos = urlPath.find('/', schemePos + 3); pathPos == std::string::npos || pathPos >= endPos)
        return {std::string::npos, std::string::npos, 0};

    const auto lastSlashPos = urlPath.rfind('/', endPos - 1);
    auto extensionPos = urlPath.rfind('.', endPos - 1);

    if (extensionPos <= lastSlashPos + 1)
        extensionPos = std::string::npos;

    return {lastSlashPos + 1, extensionPos, endPos};
}

std::string UrlUtils::getFilename(const std::string &urlPath) {
    const auto [
        beginPos,
        extensionPos,
        endPos] = getLastPathSegmentBounds_(urlPath);

    // https:://base/1name.2extension?3parameters - ✅
    // https:://base/name.2extension?3parameters/1 - ✅
    // https:://base/(1.2)name?3parameters
    // https:://base/(1.2)name3
    if (beginPos == std::string::npos)
        return "";

    return urlPath.substr(
        beginPos,
        endPos - beginPos
    );
}

std::string UrlUtils::getFileExtension(const std::string &urlPath) {
    auto [_, extensionPos, endPos] = getLastPathSegmentBounds_(urlPath);

    if (extensionPos == std::string::npos)
        return "";

    return urlPath.substr(extensionPos, endPos - extensionPos);
}

std::string UrlUtils::getFileNameFromDisposition(
    const std::string &contentDisposition
) {
    static const std::regex attachmentPattern(
        R"(^\s*attachment\s*(;|$))",
        std::regex::icase
    );

    static const std::regex fileNamePattern(
        R"regex(;\s*filename\s*=\s*(?:"((?:\\.|[^"\\])*)"|([^;\s"]+)))regex",
        std::regex::icase
    );

    if (!std::regex_search(contentDisposition, attachmentPattern))
        return "";

    std::smatch match;

    if (!std::regex_search(contentDisposition, match, fileNamePattern))
        return "";

    return match[1].matched ? match[1].str() : match[2].str();
}
