cmake_minimum_required(VERSION 3.1)

project(uibi-mu CXX)

find_package(CURL REQUIRED)

add_executable(uibi-mu main.cpp)
target_link_libraries(uibi-mu PRIVATE CURL::libcurl)