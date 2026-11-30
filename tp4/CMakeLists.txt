cmake_minimum_required(VERSION 3.24)
project(tp4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "")
set(BUILD_TESTING OFF CACHE BOOL "")
set(CPR_CURL_USE_LIBPSL OFF CACHE BOOL "")
set(CPR_ENABLE_SSL OFF CACHE BOOL "")
set(CURL_ZLIB OFF CACHE STRING "")

include(FetchContent)
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_Declare(cpr URL https://github.com/libcpr/cpr/archive/refs/tags/1.13.0.tar.gz)
FetchContent_Declare(eigen URL https://gitlab.com/libeigen/eigen/-/archive/3.4.0/eigen-3.4.0.tar.gz)
FetchContent_MakeAvailable(json cpr eigen)

add_executable(boss boss.cpp)
target_link_libraries(boss PRIVATE cpr::cpr nlohmann_json::nlohmann_json)

add_executable(minion minion.cpp)
target_link_libraries(minion PRIVATE cpr::cpr nlohmann_json::nlohmann_json Eigen3::Eigen)
