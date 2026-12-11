#include "../../include/Logger.hpp"

#include <iostream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>


std::string Logger::getCurrentTime() {
    const auto now = std::chrono::system_clock::now();

    const auto milliseconds =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()
        ).count() % 1000;

    const auto time = std::chrono::system_clock::to_time_t(
        std::chrono::time_point_cast<std::chrono::seconds>(now)
    );

    std::tm localTime{};

#ifdef _WIN32
    if (localtime_s(&localTime, &time) != 0)
        throw std::runtime_error("Ошибка получения времени");
#else
    if (localtime_r(&time, &localTime) == nullptr)
        throw std::runtime_error("Ошибка получения времени");
#endif

    std::ostringstream stream;

    stream << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S")
           << '.'
           << std::setfill('0')
           << std::setw(3)
           << milliseconds;

    return stream.str();
}

void Logger::log(const std::string& data) {
    std::lock_guard lock(logMutex_);

    clearProgress();

    std::cout << '[' << getCurrentTime() << "] "
              << data << std::endl;

    renderProgress();
}

void Logger::error(const std::string& data) {
    std::lock_guard lock(logMutex_);

    clearProgress();

    std::cerr << '[' << getCurrentTime() << "] "
          << "ERROR: " << data << std::endl;

    renderProgress();
}
