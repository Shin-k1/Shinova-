cmake_minimum_required(VERSION 3.21)
project(SHINOVA VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
find_package(Qt6 REQUIRED COMPONENTS Core Gui)

# Core (no UI): theme engine + colour detection. Later: converter backend.
add_library(shinova_core STATIC src/ThemeEngine.cpp src/ThemeEngine.h)
target_include_directories(shinova_core PUBLIC src)
target_link_libraries(shinova_core PUBLIC Qt6::Core Qt6::Gui)

add_executable(theme_test tests/theme_test.cpp)
target_link_libraries(theme_test PRIVATE shinova_core)
enable_testing()
add_test(NAME theme_test COMMAND theme_test)

# Desktop app (needs Qt 6.5+ for QtQuick.Effects blur)
find_package(Qt6 6.5 QUIET COMPONENTS Qml Quick QuickControls2)
if(Qt6Quick_FOUND)
  qt_add_executable(SHINOVA WIN32 src/main.cpp)
  qt_add_qml_module(SHINOVA URI SHINOVA VERSION 1.0
    QML_FILES qml/Main.qml qml/GlassPanel.qml)
  target_link_libraries(SHINOVA PRIVATE shinova_core Qt6::Quick Qt6::Qml)
else()
  message(WARNING "Qt 6.5+ Quick not found: building core + tests only")
endif()
