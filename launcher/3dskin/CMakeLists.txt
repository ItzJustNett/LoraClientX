cmake_minimum_required(VERSION 3.16)
project(QtProfileWidget VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6 packages
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    3DCore
    3DRender
    3DExtras
)

# Library sources
set(LIBRARY_SOURCES
    MinecraftAvatarWidget.h
    MinecraftAvatarWidget.cpp
    MinecraftModel.h
    MinecraftModel.cpp
)

# Create the library
add_library(QtProfileWidget STATIC ${LIBRARY_SOURCES})

target_link_libraries(QtProfileWidget PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::3DCore
    Qt6::3DRender
    Qt6::3DExtras
)

target_include_directories(QtProfileWidget PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Example application (optional)
add_executable(example_app
    example.cpp
)

target_link_libraries(example_app PRIVATE
    QtProfileWidget
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

# Installation
install(TARGETS QtProfileWidget
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES
    MinecraftAvatarWidget.h
    MinecraftModel.h
    DESTINATION include
)
