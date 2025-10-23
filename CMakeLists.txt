cmake_minimum_required(VERSION 4.1)
project(wl_compositor_broker)

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Core Widgets Network REQUIRED)

add_library(wl_compositor_switch_protocol INTERFACE)
target_include_directories(wl_compositor_switch_protocol INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include>
)

add_executable(wl_compositor_broker
        wl_compositor_broker/main.cpp
        wl_compositor_broker/runtime/CompositorRuntimeBroker.cpp
        wl_compositor_broker/runtime/CompositorRuntimeBroker.h
        wl_compositor_broker/core/WaylandSocket.cpp
        wl_compositor_broker/core/WaylandSocket.h
        wl_compositor_broker/core/wl-socket.h
        wl_compositor_broker/core/wl-socket.c
        wl_compositor_broker/launch/CompositorLaunch.cpp
        wl_compositor_broker/launch/CompositorLaunch.h
        wl_compositor_broker/launch/CompositorLaunchOptions.h
        wl_compositor_broker/launch/CompositorLaunchContext.h
        wl_compositor_broker/handoff/CompositorHandoffInterface.h
        wl_compositor_broker/handoff/CompositorHandoffLocalSocketServer.cpp
        wl_compositor_broker/handoff/CompositorHandoffLocalSocketServer.h
)

target_include_directories(wl_compositor_broker PRIVATE wl_compositor_broker)

target_link_libraries(wl_compositor_broker PRIVATE
        Qt::Core
        Qt::Network
        wl_compositor_switch_protocol)

add_executable(wl_compositor_switcher
        wl_compositor_switcher/main.cpp
        wl_compositor_switcher/CompositorSwitcherWidget.cpp
        wl_compositor_switcher/CompositorSwitcherWidget.h
        wl_compositor_switcher/CompositorSwitcherWidget.ui
)

target_link_libraries(wl_compositor_switcher PRIVATE
        Qt::Widgets
        Qt::Network
        wl_compositor_switch_protocol)