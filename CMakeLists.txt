cmake_minimum_required(VERSION 3.20)
project(soap_client CXX)

set(CMAKE_CXX_STANDARD 20)

find_package(CURL REQUIRED)

add_executable(app app.cpp)

target_include_directories(app PRIVATE ${CURL_INCLUDE_DIRS})

target_link_libraries(app PRIVATE ${CURL_LIBRARIES})
