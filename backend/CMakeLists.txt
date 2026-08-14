cmake_minimum_required(VERSION 3.10)
project(GestionMagasinAPI CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Threads REQUIRED)

file(GLOB SOURCES "${CMAKE_SOURCE_DIR}/src/*.cpp")

add_executable(gestion_magasin_api ${SOURCES})
target_include_directories(gestion_magasin_api PRIVATE
    "${CMAKE_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/external"
)
target_link_libraries(gestion_magasin_api PRIVATE Threads::Threads)
