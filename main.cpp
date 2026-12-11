#include <iostream>
#include <string>
#include <clocale>

#include "include/Logger.hpp"
#include "include/DownloadManager.hpp"


int main(int argc, char *argv[]) {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    Logger::log("Запуск программы");

    if (argc != 4) {
        Logger::error("Некорректное количество аргументов");
        return 1;
    }

    const std::string urlFilePath = argv[1];
    const std::string targetDirectory = argv[2];
    const std::size_t streamCount = std::stoul(argv[3]);

    Logger::log("URL файл: " + urlFilePath);
    Logger::log("Целевая директория: " + targetDirectory);
    Logger::log("Кол-во файлов для параллельной загрузки: " + std::to_string(streamCount));

    DownloadManager manager(urlFilePath, targetDirectory, streamCount);
    manager.startDownload();

    Logger::log("Завершение программы");
}
