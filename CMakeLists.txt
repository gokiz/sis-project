cmake_minimum_required(VERSION 3.16)
project(sis_project VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

include_directories(include)

add_library(sis_core
    src/Database.cpp
    src/StudentRepository.cpp
    src/StudentValidator.cpp
    src/CliParser.cpp
    src/Logger.cpp
)
target_link_libraries(sis_core PUBLIC PkgConfig::PQXX)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)

enable_testing()

add_executable(test_validation
    tests/test_validation.cpp
    src/StudentValidator.cpp
)
target_include_directories(test_validation PRIVATE include)
target_link_libraries(test_validation PRIVATE PkgConfig::PQXX)
add_test(NAME ValidationUnitTests COMMAND test_validation)


add_executable(test_crud_integration tests/test_crud_integration.cpp)
target_link_libraries(test_crud_integration PRIVATE sis_core)
add_test(NAME CrudIntegrationTests COMMAND test_crud_integration)


add_executable(test_cli tests/test_cli.cpp)
target_link_libraries(test_cli PRIVATE sis_core)
add_test(NAME CliParserTests COMMAND test_cli)
