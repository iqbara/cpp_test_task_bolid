#include <iostream>
#include <string>


int main(int argc, char *argv[]) {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    if (argv[1] == nullptr) {
        std::cerr << "Укажите путь до URL файла";
        return 1;
    }

    if (argv[2] == nullptr) {
        std::cerr << "Укажите путь до целевой директории";
        return 1;
    }

    const std::string path1 = argv[1];
    const std::string path2 = argv[2];

    std::cout << "URL файл: " << path1 << std::endl;
    std::cout << "Целевая директория: " << path2 << std::endl;
}
