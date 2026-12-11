cmake_minimum_required(VERSION 3.16)
project(url_shortener CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()
find_package(GTest REQUIRED)
add_executable(unit_tests tests/test_core.cpp)
target_include_directories(unit_tests PRIVATE src)
target_link_libraries(unit_tests GTest::gtest_main)
add_test(NAME unit COMMAND unit_tests)

find_package(httplib QUIET)
if(NOT httplib_FOUND)
    include(FetchContent)
    FetchContent_Declare(httplib
        GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
        GIT_TAG v0.18.3)
    FetchContent_MakeAvailable(httplib)
endif()

set(HINTS /opt/homebrew/opt/mysql /opt/homebrew/opt/mysql-client /opt/homebrew)
find_path(MYSQL_INCLUDE mysql.h HINTS ${HINTS} PATH_SUFFIXES include/mysql include REQUIRED)
find_library(MYSQL_LIB mysqlclient HINTS ${HINTS} PATH_SUFFIXES lib REQUIRED)
find_path(HIREDIS_INCLUDE hiredis/hiredis.h HINTS ${HINTS} PATH_SUFFIXES include REQUIRED)
find_library(HIREDIS_LIB hiredis HINTS ${HINTS} PATH_SUFFIXES lib REQUIRED)

add_executable(shortener src/main.cpp)
target_include_directories(shortener PRIVATE ${MYSQL_INCLUDE} ${HIREDIS_INCLUDE})
target_link_libraries(shortener httplib::httplib ${MYSQL_LIB} ${HIREDIS_LIB})
