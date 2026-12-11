
#include "../../include/Logger.hpp"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <unistd.h>
#endif


void Logger::initProgress(const std::size_t threadCount) {
    std::lock_guard lock(logMutex_);

#ifdef _WIN32
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    ansiEnabled_ =
        GetConsoleMode(console, &mode) &&
        SetConsoleMode(
            console,
            mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
        );
#else
    ansiEnabled_ = isatty(STDOUT_FILENO);
#endif

    progressLines_.assign(threadCount, "Ожидание");
    progressActive_ = ansiEnabled_ && threadCount > 0;

    renderProgress();
}


std::string Logger::createProgressBar(
    const std::uint64_t current,
    const std::uint64_t total
) {
    constexpr std::size_t width = 20;

    if (total == 0) {
        std::ostringstream stream;

        stream << std::fixed
               << std::setprecision(2)
               << current / (1024.0 * 1024.0)
               << " MiB (unknown size)";

        return stream.str();
    }

    const double ratio = std::min(
        1.0,
        static_cast<double>(current) / total
    );

    const auto filled =
        static_cast<std::size_t>(ratio * width);

    std::ostringstream stream;

    stream << '['
           << std::string(filled, '#')
           << std::string(width - filled, '-')
           << "] "
           << std::fixed
           << std::setprecision(1)
           << ratio * 100.0
           << '%';

    return stream.str();
}


void Logger::clearProgress() {
    if (!progressActive_)
        return;

    for (std::size_t i = 0; i < progressLines_.size(); ++i)
        std::cout << "\033[1A\r\033[2K";
}


void Logger::renderProgress() {
    if (!progressActive_)
        return;

    for (std::size_t i = 0; i < progressLines_.size(); ++i) {
        std::cout << "[Thread " << i + 1 << "] "
                  << progressLines_[i] << '\n';
    }

    std::cout << std::flush;
}


void Logger::progress(
    const std::size_t threadId,
    const std::string& filename,
    const std::uint64_t current,
    const std::uint64_t total
) {
    std::lock_guard lock(logMutex_);

    if (!progressActive_ ||
        threadId >= progressLines_.size())
        return;

    clearProgress();

    progressLines_[threadId] =
        createProgressBar(current, total) +
        " " + filename.substr(0, 25);

    renderProgress();
}


void Logger::finishProgress(
    const std::size_t threadId,
    const std::string& message
) {
    std::lock_guard lock(logMutex_);

    if (!progressActive_ ||
        threadId >= progressLines_.size())
        return;

    clearProgress();

    progressLines_[threadId] = message;

    renderProgress();
}


void Logger::closeProgress() {
    std::lock_guard lock(logMutex_);

    clearProgress();

    progressActive_ = false;
    progressLines_.clear();

    std::cout << std::flush;
}
