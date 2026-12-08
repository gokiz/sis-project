cmake_minimum_required(VERSION 3.16)
project(sis_project VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

include_directories(include ${PQXX_INCLUDE_DIRS})

add_library(sis_core
    src/Database.cpp
    src/StudentRepository.cpp
    src/StudentValidator.cpp
)
target_link_libraries(sis_core ${PQXX_LIBRARIES})

add_executable(sis src/main.cpp)
target_link_libraries(sis sis_core)

enable_testing()

add_executable(test_validation tests/test_validation.cpp)
target_link_libraries(test_validation sis_core)
add_test(NAME ValidationUnitTests COMMAND test_validation)

add_executable(test_crud_integration tests/test_crud_integration.cpp)
target_link_libraries(test_crud_integration sis_core)
add_test(NAME CrudIntegrationTests COMMAND test_crud_integration)
