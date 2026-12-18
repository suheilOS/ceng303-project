cmake_minimum_required(VERSION 3.16)
project(sis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(sis_core
    src/validation.cpp
    src/logger.cpp
    src/database.cpp
)
target_include_directories(sis_core PUBLIC include)
# Link libpqxx (C++ wrapper) and libpq (underlying PostgreSQL C client)
target_link_libraries(sis_core PUBLIC pqxx pq)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)

enable_testing()
add_executable(sis_tests tests/test_main.cpp)
target_link_libraries(sis_tests PRIVATE sis_core)

foreach(test_name IN ITEMS
    valid_id non_empty valid_email logger
    db_schema db_add_list db_duplicate db_update db_delete cli_exit_codes)
    add_test(NAME "${test_name}" COMMAND sis_tests "${test_name}")
endforeach()
