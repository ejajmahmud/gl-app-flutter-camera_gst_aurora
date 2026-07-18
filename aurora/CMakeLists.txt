cmake_minimum_required(VERSION 3.10)
set(PROJECT_NAME "camera_gst_aurora")
# This value is used when generating builds using this plugin, so it must
# not be changed
set(PLUGIN_NAME "camera_gst_aurora_platform_plugin")

project(${PROJECT_NAME} LANGUAGES CXX)

include(FetchContent)

add_library(${PLUGIN_NAME} SHARED
  "camera_gst_aurora_plugin.cpp"
  "channels/event_channel_image_stream.cc"
  "channels/method_channel_camera.cc"
  "channels/method_channel_device.cc"
  "gst_camera.cc"
  "gst_camera.h"
  "types/exposure_mode.cc"
  "types/focus_mode.cc"
  "types/orientation.cc"
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_search_module(GLIB IMPORTED_TARGET REQUIRED glib-2.0)
pkg_check_modules(GSTREAMER REQUIRED IMPORTED_TARGET gstreamer-1.0)
pkg_check_modules(FlutterEmbedder REQUIRED IMPORTED_TARGET flutter-embedder)
pkg_check_modules(GLES REQUIRED IMPORTED_TARGET glesv2)

include_directories(
  ${GLIB_INCLUDE_DIRS}
  ${GSTREAMER_INCLUDE_DIRS}
  ${CMAKE_CURRENT_SOURCE_DIR}
)

link_directories(
  ${GLIB_LIBRARY_DIRS}
  ${GSTREAMER_LIBRARY_DIRS}
)

set(CMAKE_CXX_FLAGS "-Wall -Wextra -Wno-psabi")
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

set_target_properties(${PLUGIN_NAME} PROPERTIES CXX_VISIBILITY_PRESET hidden)
target_link_libraries(${PLUGIN_NAME} PRIVATE PkgConfig::FlutterEmbedder  PkgConfig::GLES)

target_link_libraries(${PLUGIN_NAME} PRIVATE PkgConfig::GSTREAMER)
target_link_libraries(${PLUGIN_NAME} PRIVATE PkgConfig::GLIB)

target_include_directories(${PLUGIN_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(${PLUGIN_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include/${PROJECT_NAME})
target_include_directories(${PLUGIN_NAME} PUBLIC ${GSTREAMER_INCLUDE_DIRS})
target_include_directories(${PLUGIN_NAME} PUBLIC ${GLIB_INCLUDE_DIRS})
target_compile_definitions(${PLUGIN_NAME} PRIVATE PLUGIN_IMPL)
