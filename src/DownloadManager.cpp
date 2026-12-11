#include "../include/DownloadManager.hpp"
#include "../include/fileHandlers/FileDownloader.hpp"
#include "../include/Logger.hpp"

#include <iostream>
#include <algorithm>


void DownloadManager::startDownload() {
    urls_ = parser_.parseUrls();

    if (urls_.empty()) {
        Logger::log("Файл с URL не имеет ссылок");
        return;
    }

    urlIndex_.store(0);
    const auto threadCount = std::min(threadCount_, urls_.size());
    threads_.reserve(threadCount);

    Logger::initProgress(threadCount);

    try {
        for (std::size_t i = 0; i < threadCount; i++)
            threads_.emplace_back(&DownloadManager::threadTask_, this, i);
    } catch (...) {
        for (auto &thread: threads_)
            if (thread.joinable())
                thread.join();

        threads_.clear();
        Logger::closeProgress();

        throw;
    }

    for (auto &thread: threads_)
        if (thread.joinable())
            thread.join();

    threads_.clear();
    Logger::closeProgress();
}

void DownloadManager::threadTask_(std::size_t threadId) {
    while (true) {
        const std::size_t currentUrlIndex = urlIndex_.fetch_add(1);

        if (currentUrlIndex >= urls_.size())
            break;

        try {
            Logger::log("Начало загрузки: " + urls_[currentUrlIndex]);
            Logger::finishProgress(threadId, "Подключение...");

            const FileDownloader downloader(urls_[currentUrlIndex], targetDirectoryPath_);
            const int result = downloader.downloadFile(
            [threadId](
                        const std::uint64_t total,
                        const std::uint64_t current,
                        const std::string &filename
                        ) {
                        Logger::progress(
                            threadId,
                            filename,
                            current,
                            total
                    );
                });

            Logger::finishProgress(threadId, "Completed");
            Logger::log("Результат загрузки по URL (" + urls_[currentUrlIndex] + "): " + std::to_string(result));
        } catch (const std::exception &error) {
            Logger::error("Ошибка загрузки URL ("
                          + urls_[currentUrlIndex] + "): "
                          + error.what());

            Logger::finishProgress(threadId, "Failed");
        } catch (...) {
            Logger::error("Произошла неизвестная ошибка");

            Logger::finishProgress(threadId, "Failed");
        }
    }
}
