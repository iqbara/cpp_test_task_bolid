#pragma once

#include <string>
#include <utility>
#include <mutex>
#include <functional>

using ProgressCallback = std::function<void(
    uint64_t total,
    uint64_t current,
    const std::string &filename
)>;


class FileDownloader {
public:
    FileDownloader(std::string urlPath, std::string targetDirectory)
        : urlPath_(std::move(urlPath)),
          targetDirectoryPath_(std::move(targetDirectory)) {
    }

    [[nodiscard]] int downloadFile(ProgressCallback callback = nullptr) const;

private:
    std::string urlPath_;
    std::string targetDirectoryPath_;
    static inline std::mutex fileMutex_;
};
