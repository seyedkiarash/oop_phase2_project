cmake_minimum_required(VERSION 3.16)
project(CircuitSimulator)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Charts Network Svg)

add_executable(CircuitSimulator
resources.qrc
src/Core/main.cpp

# --- View Files ---
src/View/mainwindow.cpp
src/View/plotter.cpp
src/View/simulationdialog.cpp
src/View/componentdialog.cpp
src/View/graphicsview.cpp         # <-- New
src/View/circuitcomponent.cpp    # <-- New
src/View/resistor.cpp            # <-- New
src/View/capacitor.cpp           # <-- New
src/View/inductor.cpp            # <-- New
src/View/voltagesource.cpp       # <-- New
src/View/wire.cpp                # <-- New

# --- Model, Controller, Network ---
src/Model/circuitmodel.cpp
src/Controller/applicationcontroller.cpp
src/Network/networkmanager.cpp
)

target_include_directories(CircuitSimulator PRIVATE
${CMAKE_CURRENT_SOURCE_DIR}/src/Core
${CMAKE_CURRENT_SOURCE_DIR}/src/View
${CMAKE_CURRENT_SOURCE_DIR}/src/Model
${CMAKE_CURRENT_SOURCE_DIR}/src/Controller
${CMAKE_CURRENT_SOURCE_DIR}/src/Network
${CMAKE_CURRENT_SOURCE_DIR}/libs
)

target_link_libraries(CircuitSimulator PRIVATE
Qt6::Core
Qt6::Gui
Qt6::Widgets
Qt6::Charts
Qt6::Network
Qt6::Svg
)

