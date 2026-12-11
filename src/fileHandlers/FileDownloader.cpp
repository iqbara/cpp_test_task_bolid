#include "../../include/fileHandlers/FileDownloader.hpp"
#include "../../include/fileHandlers/FilenameResolver.hpp"
#include "../../include/UrlUtils.hpp"
#include "../../include/Logger.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <system_error>
#include <chrono>

#include "../../thirdParty/httplib.h"

namespace fs = std::filesystem;


int FileDownloader::downloadFile(ProgressCallback callback) const {
    fs::path filePath;
    fs::path directoryPath = targetDirectoryPath_;
    fs::create_directories(directoryPath);
    bool fileCreated = false;
    std::ofstream file;

    std::size_t totalBytes = 0;
    std::size_t downloadedBytes = 0;
    auto lastUpdate = std::chrono::steady_clock::now();

    const auto [baseUrl, targetRequest] = UrlUtils::splitUrl(urlPath_);
    httplib::Client client(baseUrl);

    try {
        const auto result = client.Get(targetRequest,
                                       [&](const httplib::Response &response) {
                                           if (const auto statusCode = response.status; statusCode != 200)
                                               throw std::runtime_error("Ошибка[" + std::to_string(statusCode) +
                                                                        "] при выполнении http запроса: " + urlPath_);

                                           const std::string disposition = response.get_header_value(
                                               "Content-Disposition");
                                           std::string filename = UrlUtils::getFileNameFromDisposition(disposition);

                                           if (response.has_header("Content-Length"))
                                               totalBytes = response.get_header_value_u64("Content-Length");

                                           if (filename.empty())
                                               filename = UrlUtils::getFilename(urlPath_);

                                           filename = FilenameResolver::replaceUnsupportedSymbols(filename);

                                           if (filename.empty())
                                               filename = "emptyFilename";

                                           std::lock_guard lock(fileMutex_);
                                           filename = FilenameResolver::resolve(targetDirectoryPath_, filename);
                                           filePath = directoryPath / filename;

                                           file.open(filePath, std::ios::binary);
                                           fileCreated = file.is_open();

                                           if (fileCreated && callback && totalBytes != 0)
                                               callback(
                                                   totalBytes,
                                                   0,
                                                   filename
                                               );

                                           return fileCreated;
                                       },
                                       [&](const char *data, const std::size_t size) {
                                           file.write(data, static_cast<std::streamsize>(size));

                                           if (!file)
                                               return false;

                                           downloadedBytes += size;

                                           if (const auto now = std::chrono::steady_clock::now();
                                               callback && now - lastUpdate > std::chrono::milliseconds(100)) {
                                               callback(totalBytes, downloadedBytes, filePath.filename().string());

                                               lastUpdate = now;
                                           }

                                           return true;
                                       });

        if (!result)
            throw std::runtime_error(
                "Не удалось загрузить файл: " + urlPath_ + ". Причина: " + httplib::to_string(result.error()));

        if (result->status != 200)
            throw std::runtime_error(
                "Ошибка[" + std::to_string(result->status) +
                "] при выполнении HTTP-запроса: " + urlPath_
            );

        file.close();

        if (!file)
            throw std::runtime_error(
                "Не удалось сохранить файл: " + filePath.string()
            );

        if (callback)
            callback(totalBytes, downloadedBytes, filePath.filename().string());

        return result->status;
    } catch (...) {
        if (file.is_open())
            file.close();

        if (fileCreated) {
            std::error_code error;
            fs::remove(filePath, error);

            if (error)
                Logger::error("Не удалось удалить недокачанный файл: " + filePath.string() +
                              ". Причина: " + error.message());
        }

        throw;
    }
}
