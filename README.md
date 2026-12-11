# Multithreaded HTTP/HTTPS File Downloader

Консольное приложение на C++17 для параллельной загрузки файлов по списку URL. Разработано в рамках тестового задания компании «Болид».

## Возможности

- Загрузка по HTTP и HTTPS с отдельным соединением для каждого файла.
- Настраиваемое количество одновременно работающих потоков.
- Потоковая запись данных на диск без хранения всего файла в оперативной памяти.
- Определение имени файла по заголовку `Content-Disposition: attachment; filename=...` или URL.
- Замена недопустимых символов, обработка распространённых зарезервированных имён Windows и предотвращение перезаписи файлов.
- Автоматическое создание каталога назначения и его родительских каталогов.
- Логирование событий с точностью до миллисекунд и отдельный индикатор прогресса для каждого рабочего потока.
- Удаление недокачанного файла при обнаруженной ошибке.

## Требования и зависимости

- C++17: GCC (Linux) или MSVC (Windows 10 и новее).
- [CMake](https://cmake.org/download/) 3.16 или новее.
- [cpp-httplib](https://github.com/yhirose/cpp-httplib) **0.69.0** (MIT) — включена в репозиторий в виде `thirdParty/httplib.h`.
- [OpenSSL](https://openssl-library.org/source/) **3.0.0 или новее** (Apache-2.0) — заголовочные файлы и библиотеки для HTTPS. Использованные версии: 4.1.1 на Windows и 3.5.10 при проверке на Linux.
- Системная библиотека потоков, подключаемая через `Threads::Threads`.

OpenSSL устанавливается отдельно. На Windows необходимо использовать его сборку, совместимую с выбранной архитектурой и компилятором MSVC. libcurl не используется.

## Сборка

Клонирование репозитория:

```bash
git clone https://github.com/iqbara/cpp_test_task_bolid.git
cd cpp_test_task_bolid
```

### Linux (GCC)

Установка зависимостей для Debian/Ubuntu:

```bash
sudo apt install build-essential cmake libssl-dev
```

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++
cmake --build build --config Release
```

### Windows (MSVC)

Установите Visual Studio с компонентами разработки на C++, CMake и OpenSSL для MSVC. Например, для Visual Studio 2022 x64 (CMake 3.21 или новее):

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Если CMake не находит OpenSSL, при конфигурации дополнительно укажите его корневую директорию, например:

```powershell
cmake -S . -B build -DOPENSSL_ROOT_DIR="C:/Program Files/OpenSSL Library/openssl-4.1"
```

При динамической компоновке библиотеки OpenSSL должны быть доступны при запуске программы. Проект также можно открыть в CLion и собрать с использованием соответствующего профиля CMake.

## Запуск

Программа принимает три позиционных аргумента:

```text
cpp_task <url_file> <target_directory> <parallel_downloads>
```

| Параметр | Описание |
| --- | --- |
| `url_file` | Путь к существующему текстовому файлу в UTF-8. Каждый URL располагается на отдельной строке; поддерживаются LF и CRLF. |
| `target_directory` | Путь к каталогу для сохранения файлов. При необходимости создаётся автоматически. |
| `parallel_downloads` | Максимальное количество параллельных загрузок, целое число от 1 до 999. |

Пример файла `urls.txt`:

```text
https://bolid.ru/favicon.ico
https://bolid.ru/bld/images/logo.png
```

Linux:

```bash
./build/cpp_task ./urls.txt ./downloads 3
```

Windows (PowerShell):

```powershell
.\build\Release\cpp_task.exe .\urls.txt .\downloads 3
```

При одноконфигурационном генераторе CMake исполняемый файл Windows может находиться непосредственно в `build/cpp_task.exe`.

## Особенности работы

- Программа принимает ответы HTTP 200 OK. Для других статусов записывается сообщение об ошибке, после чего поток переходит к следующей ссылке. Автоматический переход по редиректам не выполняется.
- При отсутствии имени в `Content-Disposition` используется последний сегмент пути URL без параметров запроса и фрагмента. Если имя получить не удалось, используется `emptyFilename`.
- При совпадении имён добавляется порядковый номер перед расширением: `report.txt`, `report(1).txt`, `report(2).txt`.
- Недопустимые символы и завершающие пробелы или точки заменяются на `_`; распространённые зарезервированные имена устройств Windows получают префикс `_`.
- Выполняется не более заданного количества загрузок одновременно. Если URL меньше, чем запрошено потоков, создаётся только необходимое количество рабочих потоков.
- При известном `Content-Length` прогресс отображается в процентах, иначе — в МиБ. Индикаторы обновляются в терминалах, поддерживающих ANSI escape sequences.

### Логирование

Фиксируются запуск программы, входные параметры, начало и результат обработки каждого URL, ошибки HTTP и завершение программы. Время записывается в формате `YYYY-MM-DD HH:MM:SS.mmm`.

Пример:

```text
[2026-12-11 12:00:00.001] Запуск программы
[2026-12-11 12:00:00.002] URL файл: urls.txt
[2026-12-11 12:00:00.003] Целевая директория: downloads
[2026-12-11 12:00:00.004] Кол-во файлов для параллельной загрузки: 3
[2026-12-11 12:00:00.005] Начало загрузки: https://bolid.ru/favicon.ico
[2026-12-11 12:00:00.800] Результат загрузки по URL (https://bolid.ru/favicon.ico): 200
[2026-12-11 12:00:00.801] Завершение программы
```

Примечание: информационные сообщения выводятся в stdout, сообщения об ошибках — в stderr. Для HTTPS используется стандартная проверка сертификатов библиотеки cpp-httplib.

## Архитектура

| Компонент | Зона ответственности |
| --- | --- |
| `main.cpp` | Получение параметров командной строки, запуск менеджера и логирование жизненного цикла программы. |
| `DownloadManager` | Управление рабочими потоками, распределение URL и ожидание завершения загрузок. |
| `UrlParser` | Чтение списка URL из файла и обработка окончаний строк. |
| `UrlUtils` | Разбор URL, извлечение имени файла, расширения и имени из Content-Disposition. |
| `FileDownloader` | HTTP/HTTPS-запрос, обработка ответа, создание файла, потоковая запись данных и удаление неполного файла при ошибке. |
| `FilenameResolver` | Нормализация имени файла и подбор свободного имени. |
| `Logger` | Потокобезопасное логирование, получение времени и отображение прогресса. Реализация разделена между `Logger.cpp` и `LoggerProgress.cpp`. |

### UML-диаграмма классов

```mermaid
classDiagram
    DownloadManager *-- UrlParser
    DownloadManager ..> FileDownloader : создаёт
    DownloadManager ..> Logger : логирует
    FileDownloader ..> UrlUtils : разбирает URL
    FileDownloader ..> FilenameResolver : определяет имя
    FileDownloader ..> Logger : логирует ошибки очистки
    FileDownloader ..> HttpClient : выполняет запрос

    class DownloadManager {
        -size_t threadCount_
        -atomic urlIndex_
        -vector threads_
        -vector urls_
        +startDownload()
        -threadTask_(threadId)
    }
    class UrlParser {
        -string urlFilePath_
        +parseUrls() vector
    }
    class FileDownloader {
        -string urlPath_
        -string targetDirectoryPath_
        -mutex fileMutex_$
        +downloadFile(callback) int
    }
    class UrlUtils {
        +splitUrl(urlPath)$
        +getFilename(urlPath)$
        +getFileExtension(urlPath)$
        +getFileNameFromDisposition(contentDisposition)$
    }
    class FilenameResolver {
        +replaceUnsupportedSymbols(filename)$
        +splitFilename(filename)$
        +resolve(directory, filename)$
    }
    class Logger {
        -mutex logMutex_$
        +log(data)$
        +error(data)$
        +initProgress(threadCount)$
        +progress(threadId, filename, current, total)$
        +finishProgress(threadId, message)$
        +closeProgress()$
    }
    class HttpClient["httplib::Client"] {
        <<external>>
        +Get()
    }
```

### Многопоточность и управление памятью

`DownloadManager` создаёт рабочие потоки (`std::thread`), каждый из которых получает индекс очередного URL через атомарный счётчик (`std::atomic`). После обработки файла поток берёт следующую задачу, пока список не закончится. Менеджер ожидает завершения всех потоков через `join()`.

Выбор свободного имени и открытие файла выполняются в одной критической секции под общим `std::mutex`. Сами скачивания не блокируют друг друга. Отдельный мьютекс синхронизирует вывод логов и прогресса.

Ответ сервера обрабатывается порциями через callback cpp-httplib. Каждый блок сразу записывается в `std::ofstream`, поэтому потребление памяти не зависит от объёма скачиваемого файла и определяется в основном количеством активных потоков и размером списка URL.

## Структура проекта

```text
.
├── CMakeLists.txt
├── README.md
├── main.cpp
├── include/
│   ├── DownloadManager.hpp
│   ├── Logger.hpp
│   ├── UrlUtils.hpp
│   └── fileHandlers/
├── src/
│   ├── DownloadManager.cpp
│   ├── UrlUtils.cpp
│   ├── fileHandlers/
│   └── progress/
│       ├── Logger.cpp
│       └── LoggerProgress.cpp
├── tests/
│   ├── testUrls.txt
│   └── unit_tests.cpp
└── thirdParty/
    └── httplib.h
```

## Тестирование

Unit-тесты собираются отдельной целью `cpp_task_tests` и не требуют внешнего тестового фреймворка. Проверяются:

- разбор URL и `Content-Disposition`;
- замена запрещённых символов и зарезервированных имён, разбор расширений, разрешение конфликтов имён;
- чтение списка URL и обработка CRLF;
- вывод информационных сообщений и ошибок логгера.

После сборки:

```bash
cd build
ctest -C Release --output-on-failure
```

При проверке исходного кода на Linux с GCC 14.2.0 и OpenSSL 3.5.10 все четыре группы unit-тестов прошли успешно. Дополнительно на локальном HTTP-сервере проверены три одновременных соединения, совпадение имён файлов, статусы 302/404, очистка неполного файла после обрыва соединения и потоковая загрузка файлов размером 1 и 128 МиБ. В обоих случаях пиковое потребление памяти составило приблизительно 5 МиБ при одном рабочем потоке.
