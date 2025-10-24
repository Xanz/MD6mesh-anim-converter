cmake_minimum_required(VERSION 3.13.0)
project(md6-importer-exporter VERSION 0.0.1)
project(md6-importer-exporter LANGUAGES CXX)

file(GLOB_RECURSE SOURCES src/*.cpp)

file(GLOB_RECURSE HEADERS src/*.h)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(PUBLIC external/glm/)

add_executable(${PROJECT_NAME} ${HEADERS} ${SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE ${LIBS})
