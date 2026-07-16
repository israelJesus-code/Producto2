cmake_minimum_required(VERSION 3.20)
project(soap_client CXX)
set(CMAKE_CXX_STANDARD 20)

find_package(PkgConfig REQUIRED)
pkg_check_modules(ICU REQUIRED icu-uc icu-i18n)

add_executable(app app.cpp)
target_include_directories(app PRIVATE ${ICU_INCLUDE_DIRS})
target_link_libraries(app ${ICU_LIBRARIES})
