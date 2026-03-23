cmake_minimum_required(VERSION 3.16)

# Fix for some dependencies requiring older policy versions
set(CMAKE_POLICY_VERSION_MINIMUM "3.5")

project(LivePilot VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt configuration
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Gui Core Svg)

# Dependencies via external directory
# nlohmann/json (Header-only)
add_library(nlohmann_json INTERFACE)
target_include_directories(nlohmann_json INTERFACE ${CMAKE_SOURCE_DIR}/external/json/include)

# Source files
set(SOURCES
    src/main.cpp
    src/app/Application.cpp
    src/app/TrayManager.cpp
    src/core/ConfigManager.cpp
    src/core/ProjectIndexer.cpp
    src/core/MetadataEngine.cpp
    src/ui/MainWindow.cpp
    src/ui/MainWindow.h
    src/ui/Sidebar.cpp
    src/ui/Sidebar.h
    src/ui/Dashboard.cpp
    src/ui/Dashboard.h
    src/ui/ProjectView.cpp
    src/ui/ProjectView.h
    src/ui/SettingsView.cpp
    src/ui/SettingsView.h
)

# Executable
add_executable(${PROJECT_NAME} WIN32 ${SOURCES})

# Output directories
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE src)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE 
    Qt6::Widgets
    Qt6::Gui
    Qt6::Core
    Qt6::Svg
    nlohmann_json
    shell32
)

# Copy assets and data to output directory
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets ${CMAKE_BINARY_DIR}/assets)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/data ${CMAKE_BINARY_DIR}/data)
