cmake_minimum_required(VERSION 3.16)
project(CPU_GPU_Monitor_Mini VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)

# Enable Qt MOC, UIC, RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Source files
set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/CpuMonitor.cpp
    src/GpuMonitor.cpp
    src/WidgetOverlay.cpp
)

set(HEADERS
    src/MainWindow.h
    src/CpuMonitor.h
    src/GpuMonitor.h
    src/WidgetOverlay.h
)

# UI files
set(UIS
    ui/MainWindow.ui
)

# Add executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${UIS})

# Link Qt
target_link_libraries(${PROJECT_NAME} Qt6::Core Qt6::Widgets Qt6::Gui)

# Resources (jika ada qrc file nanti)
# qt6_add_resources(${PROJECT_NAME} "resources" FILES resources.qrc)  # Uncomment jika perlu

# Install (optional)
install(TARGETS ${PROJECT_NAME} DESTINATION bin)