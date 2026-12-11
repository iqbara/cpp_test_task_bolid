#include "../include/UrlUtils.hpp"
#include "../include/Logger.hpp"
#include "../include/fileHandlers/FilenameResolver.hpp"
#include "../include/fileHandlers/UrlParser.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <stdexcept>
#include <chrono>

namespace fs = std::filesystem;

// Простая проверка
#define CHECK(condition) \
    do { \
        if (!(condition)) \
            throw std::runtime_error( \
                "Test failed: " #condition \
            ); \
    } while (false)

// Проверка выбрасывания исключения
template<typename Function>
void checkThrows(Function function) {
    bool thrown = false;

    try {
        function();
    } catch (const std::exception &) {
        thrown = true;
    }

    CHECK(thrown);
}

// Временная директория для тестов
const fs::path testDirectory =
        fs::temp_directory_path() /
        ("cpp_task_tests_" + std::to_string(
             std::chrono::steady_clock::now()
             .time_since_epoch().count()
         ));

// --------------------------------------------------
// UrlUtils
// --------------------------------------------------

void testUrlUtils() {
    {
        const auto [base, request] =
                UrlUtils::splitUrl(
                    "https://example.com/file.zip?download=1#section"
                );

        CHECK(base == "https://example.com");
        CHECK(request == "/file.zip?download=1");
    }

    {
        const auto [base, request] =
                UrlUtils::splitUrl(
                    "https://example.com?id=5/abc"
                );

        CHECK(base == "https://example.com");
        CHECK(request == "/?id=5/abc");
    }

    {
        const auto [base, request] =
                UrlUtils::splitUrl(
                    "https://example.com#id=5/abc"
                );

        CHECK(base == "https://example.com");
        CHECK(request == "/");
    }

    {
        CHECK(
            UrlUtils::getFilename(
                "https://example.com/files/report.pdf?download=1"
            ) == "report.pdf"
        );

        CHECK(
            UrlUtils::getFileExtension(
                "https://example.com/files/report.pdf?download=1"
            ) == ".pdf"
        );
    }

    {
        CHECK(
            UrlUtils::getFilename(
                "https://example.com/files/readme"
            ) == "readme"
        );

        CHECK(
            UrlUtils::getFileExtension(
                "https://example.com/files/readme"
            ).empty()
        );
    }

    {
        CHECK(
            UrlUtils::getFileNameFromDisposition(
                "attachment; filename=\"report.pdf\""
            ) == "report.pdf"
        );

        CHECK(
            UrlUtils::getFileNameFromDisposition(
                "Attachment; filename=report.pdf"
            ) == "report.pdf"
        );

        CHECK(
            UrlUtils::getFileNameFromDisposition(
                "inline; filename=report.pdf"
            ).empty()
        );
    }

    checkThrows([] {
        UrlUtils::splitUrl("example.com/file.pdf");
    });
}

// --------------------------------------------------
// FilenameResolver
// --------------------------------------------------

void testFilenameResolver() {
    // replaceUnsupportedSymbols
    {
        CHECK(
            FilenameResolver::replaceUnsupportedSymbols("file:name?.txt")
            == "file_name_.txt"
        );

        CHECK(
            FilenameResolver::replaceUnsupportedSymbols("CON.txt")
            == "_CON.txt"
        );

        CHECK(
            FilenameResolver::replaceUnsupportedSymbols("com1.pdf")
            == "_com1.pdf"
        );

        CHECK(
            FilenameResolver::replaceUnsupportedSymbols("CONSOLE.txt")
            == "CONSOLE.txt"
        );

        CHECK(
            FilenameResolver::replaceUnsupportedSymbols("report.txt...")
            == "report.txt___"
        );

        CHECK(
            FilenameResolver::replaceUnsupportedSymbols("report.txt ")
            == "report.txt_"
        );

        CHECK(
            FilenameResolver::replaceUnsupportedSymbols("..")
            == "__"
        );

        CHECK(
            FilenameResolver::replaceUnsupportedSymbols("report.pdf")
            == "report.pdf"
        );

        CHECK(
            FilenameResolver::replaceUnsupportedSymbols("").empty()
        );
    }

    // splitFilename
    {
        const auto [name, extension] =
                FilenameResolver::splitFilename("archive.tar.gz");

        CHECK(name == "archive.tar");
        CHECK(extension == ".gz");
    }

    {
        const auto [name, extension] =
                FilenameResolver::splitFilename("README");

        CHECK(name == "README");
        CHECK(extension.empty());
    }

    {
        const auto [name, extension] =
                FilenameResolver::splitFilename(".env");

        CHECK(name == ".env");
        CHECK(extension.empty());
    }

    // resolve
    fs::create_directories(testDirectory);

    {
        const std::string filename = "report.txt";

        CHECK(
            FilenameResolver::resolve(
                testDirectory.string(), filename
            ) == "report.txt"
        );

        std::ofstream(testDirectory / "report.txt");

        CHECK(
            FilenameResolver::resolve(
                testDirectory.string(), filename
            ) == "report(1).txt"
        );

        std::ofstream(testDirectory / "report(1).txt");

        CHECK(
            FilenameResolver::resolve(
                testDirectory.string(), filename
            ) == "report(2).txt"
        );
    }
}

// --------------------------------------------------
// UrlParser
// --------------------------------------------------

void testUrlParser() {
    const fs::path urlFile = testDirectory / "urls.txt";

    {
        std::ofstream file(urlFile, std::ios::binary);

        file << "https://example.com/1.zip\r\n"
                << "\r\n"
                << "https://example.com/2.pdf\r\n"
                << "https://example.com/3.txt";
    }

    {
        const UrlParser parser(urlFile.string());
        const auto urls = parser.parseUrls();

        CHECK(urls.size() == 3);

        CHECK(urls[0] == "https://example.com/1.zip");
        CHECK(urls[1] == "https://example.com/2.pdf");
        CHECK(urls[2] == "https://example.com/3.txt");
    }

    checkThrows([] {
        const UrlParser parser(
            (testDirectory / "missing.txt").string()
        );

        parser.parseUrls();
    });
}

// --------------------------------------------------
// Logger
// --------------------------------------------------

void testLogger() {
    std::ostringstream output;
    std::ostringstream errors;

    auto *oldOut = std::cout.rdbuf(output.rdbuf());
    auto *oldErr = std::cerr.rdbuf(errors.rdbuf());

    try {
        Logger::log("Test message");
        Logger::error("Test error");
    } catch (...) {
        std::cout.rdbuf(oldOut);
        std::cerr.rdbuf(oldErr);
        throw;
    }

    std::cout.rdbuf(oldOut);
    std::cerr.rdbuf(oldErr);

    CHECK(output.str().find("Test message") != std::string::npos);
    CHECK(errors.str().find("Test error") != std::string::npos);

    CHECK(output.str().find('[') != std::string::npos);
    CHECK(errors.str().find('[') != std::string::npos);
}

// --------------------------------------------------
// Main
// --------------------------------------------------

int main() {
    fs::create_directories(testDirectory);

    try {
        testUrlUtils();
        std::cout << "[OK] UrlUtils\n";

        testFilenameResolver();
        std::cout << "[OK] FilenameResolver\n";

        testUrlParser();
        std::cout << "[OK] UrlParser\n";

        testLogger();
        std::cout << "[OK] Logger\n";

        fs::remove_all(testDirectory);

        std::cout << "\nAll tests passed!\n";
        return 0;
    } catch (const std::exception &error) {
        fs::remove_all(testDirectory);

        std::cerr << "\n[FAILED] " << error.what() << '\n';
        return 1;
    }
}
