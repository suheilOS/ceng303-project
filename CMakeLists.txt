cmake_minimum_required(VERSION 3.16)
project(sis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sis src/main.cpp)
# Link libpqxx (C++ wrapper) and libpq (underlying PostgreSQL C client)
target_link_libraries(sis PRIVATE pqxx pq)
