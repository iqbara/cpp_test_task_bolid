#pragma once

#include <mutex>
#include <string>
#include <vector>


class Logger {
public:
    Logger() = delete;
    static void log(const std::string& data);
    static void error(const std::string& data);

    // Progress
    static void initProgress(std::size_t threadCount);

    static void progress(
        std::size_t threadId,
        const std::string& filename,
        std::uint64_t current,
        std::uint64_t total
    );

    static void finishProgress(
        std::size_t threadId,
        const std::string& message
    );

    static void closeProgress();

private:
    static inline std::mutex logMutex_;

    static std::string getCurrentTime();

    // Progress
    static inline std::vector<std::string> progressLines_;
    static inline bool progressActive_ = false;
    static inline bool ansiEnabled_ = false;

    static std::string createProgressBar(
        std::uint64_t current,
        std::uint64_t total
    );

    static void renderProgress();
    static void clearProgress();
};
