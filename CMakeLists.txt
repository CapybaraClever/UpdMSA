cmake_minimum_required(VERSION 3.16)

project(MusicArchive VERSION 1.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

set(SOURCES
    src/main.cpp
    src/application/MusicArchiveService.cpp
    src/infrastructure/BitCounter.cpp
    src/infrastructure/MsaFileRepository.cpp
    src/presentation/AddSongDialog.cpp
    src/presentation/MainController.cpp
    src/presentation/MainWindow.cpp
)

set(HEADERS
    src/domain/Song.h
    src/application/IMusicArchiveRepository.h
    src/application/MusicArchiveService.h
    src/infrastructure/BitCounter.h
    src/infrastructure/MsaErrorTexts.h
    src/infrastructure/MsaFileRepository.h
    src/presentation/AddSongDialog.h
    src/presentation/MainController.h
    src/presentation/MainWindow.h
)

add_executable(MusicArchive WIN32
    ${SOURCES}
    ${HEADERS}
)

target_link_libraries(MusicArchive PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

target_include_directories(MusicArchive PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(MSVC)
    target_compile_options(MusicArchive PRIVATE /W4 /permissive-)
endif()
