cmake_minimum_required(VERSION 3.16)
project(sis_project VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

include_directories(include ${PQXX_INCLUDE_DIRS})

add_executable(sis
	src/main.cpp
	src/Database.cpp
	src/StudentRepository.cpp
)

target_link_libraries(sis ${PQXX_LIBRARIES})


