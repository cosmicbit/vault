cmake_minimum_required(VERSION 3.20)

project(Vault VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SQLite3 REQUIRED)

add_library(vault
    src/database/Database.cpp
    src/database/SchemaManager.cpp
    src/database/Statement.cpp
    src/people/PersonRepository.cpp
    src/utils/FileUtils.cpp
)

add_executable(vault_cli
    src/main.cpp
)

target_link_libraries(vault_cli PRIVATE
    vault
)

target_include_directories(vault
    PUBLIC
        include
)

target_link_libraries(vault
    PRIVATE
        SQLite::SQLite3
)