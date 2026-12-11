#pragma once

#include <vector>
#include <thread>
#include <atomic>
#include <mutex>
#include <utility>
#include <string>
#include <cstddef>

#include "fileHandlers/UrlParser.hpp"


class DownloadManager {
public:
    DownloadManager(const std::string &urlFilePath,
                    std::string targetPath,
                    const std::size_t threadCount)
        : threadCount_(threadCount),
          targetDirectoryPath_(std::move(targetPath)),
          parser_(urlFilePath) {
    }

    void startDownload();
private:
    const std::size_t threadCount_;
    std::string targetDirectoryPath_;
    std::atomic<std::size_t> urlIndex_{0};
    std::vector<std::thread> threads_;
    std::vector<std::string> urls_;

    UrlParser parser_;

    void threadTask_(std::size_t threadId);
};
