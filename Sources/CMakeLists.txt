cmake_minimum_required(VERSION 3.10)

project(com.tedchamb.cpu VERSION 1.2)

find_package(PkgConfig REQUIRED)
pkg_check_modules(CAIRO REQUIRED cairo)

include_directories(${CAIRO_INCLUDE_DIRS})
message(STATUS "Cairo Include Dirs: ${CAIRO_INCLUDE_DIRS}")
link_directories(${CAIRO_LIBRARY_DIRS})
message(STATUS "Cairo Library Dirs: ${CAIRO_LIBRARY_DIRS}")

if (APPLE)
  set(
    STREAMDECK_PLUGIN_DIR
    "$ENV{HOME}/Library/ApplicationSupport/com.elgato.StreamDeck/Plugins"
  )
endif()
set(
  CMAKE_INSTALL_PREFIX
  "${STREAMDECK_PLUGIN_DIR}/${CMAKE_PROJECT_NAME}"
  CACHE STRING "See cmake documentation"
)

set(CMAKE_CXX_STANDARD 11)
set(CXX_STANDARD_REQUIRED true)
if (MSVC)
  add_definitions("/Zc:__cplusplus" -DUNICODE=1)
endif()
include_directories("${CMAKE_SOURCE_DIR}")

include("StreamDeckSDK.cmake")

set(
  SOURCES
  MyStreamDeckPlugin.cpp
  main.cpp
)
if (APPLE)
  list(APPEND SOURCES macOS/CpuUsageHelper.cpp)
elseif (WIN32)
  list(APPEND SOURCES Windows/CpuUsageHelper.cpp)
endif()
add_executable(
  cpu
  ${SOURCES}
)
target_link_libraries(cpu StreamDeckSDK)
target_link_libraries(cpu ${CAIRO_LIBRARIES})
message(STATUS "Cairo Libraries: ${CAIRO_LIBRARIES}")
