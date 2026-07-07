cmake_minimum_required(VERSION 3.20)

project(Vault VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SQLite3 REQUIRED)

add_executable(vault
    src/main.cpp
    src/database/Database.cpp
    src/database/SchemaManager.cpp
    src/utils/FileUtils.cpp
)

target_include_directories(vault PRIVATE
    include
)

target_link_libraries(vault PRIVATE
    SQLite::SQLite3
)