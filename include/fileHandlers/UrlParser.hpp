#pragma once

#include <string>
#include <vector>
#include <utility>


class UrlParser {
public:
    explicit UrlParser(std::string urlFilePath) : urlFilePath_(std::move(urlFilePath)) {}
    [[nodiscard]] std::vector<std::string> parseUrls() const;

private:
    std::string urlFilePath_;
};
