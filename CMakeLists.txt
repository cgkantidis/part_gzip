cmake_minimum_required(VERSION 3.20..4.1.1)

project(part_gzip VERSION 1.0.0 LANGUAGES CXX)

# generate the compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(functions.cmake REQUIRED)

find_package(ZLIB REQUIRED)

add_executable(part_gzip part_gzip.cpp)
target_link_libraries(part_gzip PRIVATE compilation_options sanitizer_options ZLIB::ZLIB)
install(TARGETS part_gzip RUNTIME DESTINATION bin)
