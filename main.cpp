#include "iostream"

using namespace std;


int main(int argc, char *argv[]) {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    if (argv[1] == nullptr) {
        std::cout << "Укажите путь до URL файла";
        return 0;
    }

    if (argv[2] == nullptr) {
        std::cout << "Укажите путь до целевой директории";
        return 0;
    }

    std::string path1 = argv[1];
    std::string path2 = argv[2];


    std::cout << "URL файл: " << path1 << std::endl;
    std::cout << "Целевая директория: " << path2 << std::endl;
}
