cmake_minimum_required(VERSION 3.16)
project(cpp_task)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)

add_executable(cpp_task main.cpp
        include/fileHandlers/FileDownloader.hpp
        include/DownloadManager.hpp
        include/fileHandlers/FilenameResolver.hpp
        include/fileHandlers/UrlParser.hpp
        src/fileHandlers/FilenameResolver.cpp
        src/fileHandlers/FileDownloader.cpp
        src/fileHandlers/UrlParser.cpp
        src/DownloadManager.cpp
        src/UrlUtils.cpp
        include/Logger.hpp
        src/progress/Logger.cpp
        src/progress/LoggerProgress.cpp
)

target_compile_definitions(cpp_task PRIVATE CPPHTTPLIB_OPENSSL_SUPPORT)
target_link_libraries(cpp_task PRIVATE OpenSSL::SSL OpenSSL::Crypto Threads::Threads)

if(WIN32)
    target_link_libraries(cpp_task PRIVATE ws2_32 crypt32)
endif()


enable_testing()

add_executable(cpp_task_tests
        tests/unit_tests.cpp
        src/UrlUtils.cpp
        include/Logger.hpp
        src/progress/Logger.cpp
        src/progress/LoggerProgress.cpp
        src/fileHandlers/FilenameResolver.cpp
        src/fileHandlers/UrlParser.cpp
)

target_include_directories(cpp_task_tests PRIVATE include)

add_test(
        NAME cpp_task_tests
        COMMAND cpp_task_tests
)
