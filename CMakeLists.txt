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
