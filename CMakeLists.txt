cmake_minimum_required(VERSION 3.16)
project(MovieTheater LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Code from all four sections, shared by the console app and the GUI.
# main.cpp is left out so each app can have its own main().
file(GLOB CORE_SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM CORE_SOURCES ${CMAKE_SOURCE_DIR}/src/main.cpp)
add_library(theater_core STATIC ${CORE_SOURCES})
target_include_directories(theater_core PUBLIC ${CMAKE_SOURCE_DIR}/include)

# Console app
add_executable(theater ${CMAKE_SOURCE_DIR}/src/main.cpp)
target_link_libraries(theater PRIVATE theater_core)

# Qt GUI. Only built when Qt is installed, so the console app still builds
# for anyone without Qt.
find_package(QT NAMES Qt6 Qt5 QUIET COMPONENTS Widgets)
if(QT_FOUND)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)
    add_executable(theater_gui WIN32
        ${CMAKE_SOURCE_DIR}/gui/main.cpp
        ${CMAKE_SOURCE_DIR}/gui/MainWindow.cpp
        ${CMAKE_SOURCE_DIR}/gui/MainWindow.h)
    target_link_libraries(theater_gui PRIVATE theater_core Qt${QT_VERSION_MAJOR}::Widgets)

    # On Windows, copy the Qt DLLs next to theater_gui.exe so it runs from
    # Visual Studio or by double-clicking.
    if(WIN32)
        get_target_property(QMAKE_PATH Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
        get_filename_component(QT_BIN_DIR "${QMAKE_PATH}" DIRECTORY)
        find_program(WINDEPLOYQT windeployqt HINTS "${QT_BIN_DIR}")
        if(WINDEPLOYQT)
            add_custom_command(TARGET theater_gui POST_BUILD
                COMMAND "${WINDEPLOYQT}" --no-translations "$<TARGET_FILE:theater_gui>")
        endif()
    endif()
else()
    message(STATUS "Qt not found: building the console app only. "
                   "Set CMAKE_PREFIX_PATH to your Qt folder to build theater_gui.")
endif()
