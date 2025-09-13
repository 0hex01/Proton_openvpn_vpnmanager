cmake_minimum_required(VERSION 3.16)
project(VPNManager VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Widgets Network Svg REQUIRED)

# Add resources
qt_add_resources(RESOURCE_FILES
    resources.qrc
)

# Set up UI files
set(UI_FILES
    src/mainwindow.ui
)

# Set up source files
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/vpnmanager.cpp
    src/vpnmanager.h
    src/credentialmanager.cpp
    src/credentialmanager.h
    src/vpnserver.cpp
    src/vpnserver.h
)

# Add the executable
add_executable(vpnman
    ${SOURCES}
    ${UI_FILES}
    ${RESOURCE_FILES}
)

target_link_libraries(vpnman PRIVATE
    Qt6::Widgets
    Qt6::Network
)

install(TARGETS vpnman DESTINATION bin)
