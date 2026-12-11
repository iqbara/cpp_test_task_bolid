#include "../../include/fileHandlers/UrlParser.hpp"

#include <stdexcept>
#include <fstream>


std::vector<std::string> UrlParser::parseUrls() const {
    std::vector<std::string> urls;

    std::ifstream urlFile(urlFilePath_);

    if (!urlFile.is_open())
        throw std::runtime_error("Ошибка открытия URL файла: " + urlFilePath_);

    std::string url;

    while (std::getline(urlFile, url)) {
        if (!url.empty() && url.back() == '\r')
            url.pop_back();

        if (!url.empty())
            urls.push_back(url);
    }

    if (urlFile.bad() || !urlFile.eof())
        throw std::runtime_error("Ошибка при чтении файла: " + urlFilePath_);

    return urls;
}
